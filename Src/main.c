#include <stdio.h>
#include "gpio.h"
#include "usart.h"
#include "timer.h"
#include "util.h"
#include "SPI.h"
#include "Application.h"
#include "SX1272.h"

int main(void){

	uint8_t buf[64];
	int16_t n;

	uint8_t cmd = 0xAD;

	FPU_Init();
	GPIO_Init();
	TIM2_Init();
	USART2_Init();
	SYSTICK_Init();

	SPI1_Init();
	App_InitLora();
	//App_Init(&capteur);

	while(1){
		SYSTICK_Delay(1000);

		App_SendLora(&cmd);


		printf("SX1272 : mode reception\r\n");
		SX1272_StartRx();

		while(1){
			n = SX1272_Receive(buf, sizeof(buf));
			if(n > 0){
				printf("Recu %d octet(s) :\r\n", n);
				for(int16_t i = 0; i < n; i++){
					printf(" 0x%02X \r\n", buf[i]);
				}
			}
			else if(n < 0){
				printf("Erreur CRC\r\n");
			}
		}

		//temperature = App_Temperature(&capteur);
		//rapport     = App_Luminosite(temperature, 23, 25);

		//printf("Temperature : %.2f C\n\r", temperature);
		//printf("Rapport cyclique : %d.%d %%\n\r", rapport / 10, rapport % 10);
	}
}
