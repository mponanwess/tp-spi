#include "SPI.h"
#include "SX1272.h"
#include "timer.h"

#define REG_FIFO            0x00
#define REG_OPMODE          0x01
#define REG_FRF_MSB         0x06
#define REG_FRF_MID         0x07
#define REG_FRF_LSB         0x08
#define REG_PA_CONFIG       0x09
#define REG_FIFO_ADDR_PTR   0x0D
#define REG_FIFO_TX_BASE    0x0E
#define REG_IRQ_FLAGS       0x12
#define REG_MODEM_CONFIG1   0x1D
#define REG_MODEM_CONFIG2   0x1E
#define REG_PAYLOAD_LENGTH  0x22
#define REG_VERSION         0x42

#define MODE_LORA           0x80
#define MODE_SLEEP          0x00
#define MODE_STDBY          0x01
#define MODE_TX             0x03

#define IRQ_TX_DONE         0x08
#define REG_FIFO_RX_BASE     0x0F
#define REG_FIFO_RX_CURRENT  0x10
#define REG_RX_NB_BYTES      0x13
#define REG_PKT_SNR          0x19
#define REG_PKT_RSSI         0x1A

#define MODE_RX_CONTINUOUS   0x05

#define IRQ_RX_DONE          0x40
#define IRQ_CRC_ERROR        0x20

void SX1272_StartRx(void){
	SX1272_WriteReg(REG_OPMODE, MODE_LORA | MODE_STDBY);
	SX1272_WriteReg(REG_FIFO_RX_BASE, 0x00);
	SX1272_WriteReg(REG_FIFO_ADDR_PTR, 0x00);
	SX1272_WriteReg(REG_IRQ_FLAGS, 0xFF);
	SX1272_WriteReg(REG_OPMODE, MODE_LORA | MODE_RX_CONTINUOUS);
}

// Renvoie le nombre d'octets reçus, 0 si rien, -1 si erreur CRC
int16_t SX1272_Receive(uint8_t *buf, uint8_t maxLen){
	uint8_t irq = SX1272_ReadReg(REG_IRQ_FLAGS);

	if(!(irq & IRQ_RX_DONE)) return 0;               // pas encore de paquet

	SX1272_WriteReg(REG_IRQ_FLAGS, 0xFF);            // effacer les drapeaux

	if(irq & IRQ_CRC_ERROR) return -1;               // paquet corrompu

	uint8_t len = SX1272_ReadReg(REG_RX_NB_BYTES);
	if(len > maxLen) len = maxLen;

	// Placer le pointeur sur le début du paquet reçu
	SX1272_WriteReg(REG_FIFO_ADDR_PTR, SX1272_ReadReg(REG_FIFO_RX_CURRENT));
	for(uint8_t i = 0; i < len; i++){
		buf[i] = SX1272_ReadReg(REG_FIFO);
	}
	return len;
}

uint8_t SX1272_Init(void){
	if(SX1272_ReadReg(REG_VERSION) != 0x22) return 0;   // échec SPI ou mauvais composant

	// Passage en LoRa : uniquement possible en sleep
	SX1272_WriteReg(REG_OPMODE, MODE_SLEEP);
	SX1272_WriteReg(REG_OPMODE, MODE_LORA);
	SYSTICK_Delay(10);

	// Fréquence 868,1 MHz : Frf = 868,1e6 * 2^19 / 32e6 = 0xD90666
	SX1272_WriteReg(REG_FRF_MSB, 0xD8);
	SX1272_WriteReg(REG_FRF_MID, 0xC0);
	SX1272_WriteReg(REG_FRF_LSB, 0x00);

	// Puissance : RFIO, OutputPower = 15 -> Pout = -1 + 15 = 14 dBm
	// (si ton module est câblé sur PA_BOOST : 0x80 | puissance, Pout = 2 + OutputPower)
	SX1272_WriteReg(REG_PA_CONFIG, 0x0F);

	// BW 125 kHz (00) | CR 4/5 (001) | en-tête explicite (0) | CRC ON (1) | LDRO off (0)
	SX1272_WriteReg(REG_MODEM_CONFIG1, 0x0A);

	// SF7 (0111) | AGC auto (bit 2)
	SX1272_WriteReg(REG_MODEM_CONFIG2, 0x74);

	// Zone TX au début de la FIFO
	SX1272_WriteReg(REG_FIFO_TX_BASE, 0x00);

	SX1272_WriteReg(REG_OPMODE, MODE_STDBY);
	return 1;
}

void SX1272_SendLora(uint8_t *data, uint8_t len){
	SX1272_WriteReg(REG_OPMODE, MODE_LORA);

	// Remplissage de la FIFO
	SX1272_WriteReg(REG_FIFO_ADDR_PTR, 0x00);
	for(uint8_t i = 0; i < len; i++){
		SX1272_WriteReg(REG_FIFO, data[i]);   // le pointeur s'incrémente tout seul
	}
	SX1272_WriteReg(REG_PAYLOAD_LENGTH, len);

	// Effacer les IRQ puis lancer l'émission
	SX1272_WriteReg(REG_IRQ_FLAGS, 0xFF);
	SX1272_WriteReg(REG_OPMODE, MODE_LORA | MODE_TX);

	// Attendre la fin de l'émission
	while(!(SX1272_ReadReg(REG_IRQ_FLAGS) & IRQ_TX_DONE));
	SX1272_WriteReg(REG_IRQ_FLAGS, IRQ_TX_DONE);
	// le SX1272 repasse tout seul en standby après TxDone
}

void SX1272_WriteReg(uint8_t regAddr, uint8_t regData){
	SPI1_ResetSS();
	SPI1_TransmitReceive(regAddr | 0x80);
	SPI1_TransmitReceive(regData);
	SPI1_SetSS();
}

uint8_t SX1272_ReadReg(uint8_t regAddr){
	uint8_t answer = 0;
	SPI1_ResetSS();
	SPI1_TransmitReceive(regAddr & 0x7F);
	answer = SPI1_TransmitReceive(0xAD);
	SPI1_SetSS();
	return answer;
}
