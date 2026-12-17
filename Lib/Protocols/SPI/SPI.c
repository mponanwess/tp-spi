#include "spi.h"

void SPI1_Init(void){
	// 1. Horloges
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN;
	RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;

	// 2a. PA5, PA6, PA7 en alternate function (MODER = 10)
	GPIOA->MODER &= ~(GPIO_MODER_MODER5 | GPIO_MODER_MODER6 | GPIO_MODER_MODER7);
	GPIOA->MODER |=  (GPIO_MODER_MODER5_1 | GPIO_MODER_MODER6_1 | GPIO_MODER_MODER7_1);

	// AF5 (0101) dans AFRL (AFR[0])
	GPIOA->AFR[0] &= ~(GPIO_AFRL_AFSEL5 | GPIO_AFRL_AFSEL6 | GPIO_AFRL_AFSEL7);
	GPIOA->AFR[0] |=  ((5U << GPIO_AFRL_AFSEL5_Pos)
	                 | (5U << GPIO_AFRL_AFSEL6_Pos)
	                 | (5U << GPIO_AFRL_AFSEL7_Pos));

	// Medium speed (01) pour PA5 (SCK) et PA7 (MOSI)
	GPIOA->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED5 | GPIO_OSPEEDR_OSPEED7);
	GPIOA->OSPEEDR |=  (GPIO_OSPEEDR_OSPEED5_0 | GPIO_OSPEEDR_OSPEED7_0);

	// 2b. PB6 en sortie (MODER = 01), repos à l'état haut
	GPIOB->MODER &= ~GPIO_MODER_MODER6;
	GPIOB->MODER |=  GPIO_MODER_MODER6_0;

	// 3. Config SPI : maître, NSS logiciel, horloge /16 (BR = 011), mode 0, 8 bits
	SPI1->CR1 = 0;
	SPI1->CR1 |= SPI_CR1_MSTR
	           | SPI_CR1_SSM | SPI_CR1_SSI
	           | SPI_CR1_BR_0 | SPI_CR1_BR_1;
	SPI1->CR1 |= SPI_CR1_SPE;              // activer le SPI en dernier
}

uint8_t SPI1_TransmitReceive(uint8_t spiData){
	while(!(SPI1->SR & SPI_SR_TXE));      // attendre que le buffer TX soit libre
	*(volatile uint8_t *)&SPI1->DR = spiData;  // écriture 8 bits
	while(!(SPI1->SR & SPI_SR_RXNE));     // attendre la réception
	return *(volatile uint8_t *)&SPI1->DR;
}

void SPI1_ResetSS(void){
	GPIO_ResetPin(GPIOB, 6);
}

void SPI1_SetSS(void){
	GPIO_SetPin(GPIOB, 6);
}


