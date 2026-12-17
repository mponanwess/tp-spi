#include <stdint.h>
#include <stm32f446xx.h>
#include "main.h"
#include "gpio.h"

void GPIO_Init(void){
	/* Clock Init */
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN |RCC_AHB1ENR_GPIOCEN;

	GPIOA->MODER &= ~(3U <<(8*2));
	GPIOA->MODER |= (1U <<(8*2));

	GPIOA->OTYPER |= (1U << 8);

	GPIO_Pullup(GPIOA,8);					//pull-up Onewire
}


void GPIO_SetPin(GPIO_TypeDef* GPIO, uint16_t pin){
	GPIO->ODR |= 1 << pin ;
}

void GPIO_ResetPin(GPIO_TypeDef* GPIO, uint16_t pin){
	GPIO->ODR &= ~(1 << pin) ;
}

void GPIO_TogglePin(GPIO_TypeDef* GPIO, uint16_t pin){
	GPIO->ODR ^= 1 << pin ;
}

uint16_t GPIO_ReadPin(GPIO_TypeDef* GPIO, uint16_t pin){
	if((GPIO->IDR & (1 << pin)) !=0)	return 1;
	else 								return 0;
}

void GPIO_Pullup(GPIO_TypeDef* GPIO, uint16_t pin){
	GPIO->PUPDR |= 01 << (pin*2);
}

void GPIO_Pulldown(GPIO_TypeDef* GPIO, uint16_t pin){
	GPIO->PUPDR |= 10 << (pin*2);
}

void GPIO_Nopull(GPIO_TypeDef* GPIO, uint16_t pin){
	GPIO->PUPDR |= 00 << (pin*2);
}
