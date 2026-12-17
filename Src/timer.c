#include <stdint.h>
#include "stm32f446xx.h"
#include "timer.h"

uint32_t SystemCoreClock = 16000000;
uint32_t ticks = 0;

//////////////////////////////////////////////
////////////// SYSTICK TIMER /////////////////
//////////////////////////////////////////////

void SYSTICK_Init(void){
	SysTick_Config(SystemCoreClock / 1000);
}

/**
 * Millisecond delays with Systick Timer, blocking function
 * @param delay : milliseconds to wait
 */
void SYSTICK_Delay(uint32_t Delay)
{
	uint32_t tickstart = SYSTICK_Get();

	while((SYSTICK_Get() - tickstart) < Delay);
}

uint32_t SYSTICK_Get(void){
	return ticks;
}

//////////////////////////////////////////////
////////////// DW TIMER //////////////////////
//////////////////////////////////////////////

void DWT_Init(void)
{
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
	//    DWT->LAR = 0xC5ACCE55;  // For Cortex M7
	DWT->CYCCNT = 0;
	DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

/**
 * Microsecond delays with DW Timer, blocking function
 * @param _us : microseconds to wait
 */
void DWT_Delay(uint32_t _us)
{
	uint32_t startTick  = DWT->CYCCNT;
	uint32_t targetTick = DWT->CYCCNT + _us * (SystemCoreClock/1000000);

	// No overflow
	if (targetTick > startTick)
		while (DWT->CYCCNT < targetTick);

	// With overflow
	else
		while (DWT->CYCCNT > startTick || DWT->CYCCNT < targetTick);

}



// Get MCO HSE to PA8 (D7)
// the MCO1PRE[2:0] and MCO1[1:0]


//////////////////////////////////////////////
///////////////// DELAY US ///////////////////
//////////////////////////////////////////////

void TIM2_Init(void){
	RCC->APB1ENR |=RCC_APB1ENR_TIM2EN;
	TIM2->PSC = (SystemCoreClock / 1000000) -1;
	TIM2->ARR = 0xFFFFFFFF;
	TIM2->EGR = TIM_EGR_UG;
	TIM2->CR1 |= TIM_CR1_CEN;
}

void delay_us(uint32_t micro){
	uint32_t start = TIM2->CNT;
	while((TIM2->CNT- start) <= micro){}
}

//////////////////////////////////////////////
/////////////////// PWM //////////////////////
//////////////////////////////////////////////

void PWM_Init(void){
	/* 1. Horloges */
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

	/* 2. PA6 en fonction alternative AF2 (= TIM3_CH1) */
	GPIOA->MODER  &= ~(3U << (6*2));
	GPIOA->MODER  |=  (2U << (6*2));        // 10 = alternate function
	GPIOA->AFR[0] &= ~(0xFU << (6*4));
	GPIOA->AFR[0] |=  (2U   << (6*4));      // AF2 ; AFR[0] = broches 0-7, AFR[1] = 8-15

	/* 3. Fréquence : 16 MHz / (PSC+1) / (ARR+1) = 16 MHz / 16 / 1000 = 1 kHz */
	TIM3->PSC  = 16 - 1;                     // compteur à 1 MHz
	TIM3->ARR  = 1000 - 1;                   // période de 1000 µs

	/* 4. Rapport cyclique : CCR1 / (ARR+1) */
	TIM3->CCR1 = 500;                        // 50 %

	/* 5. Canal 1 en mode PWM 1 */
	TIM3->CCMR1 &= ~TIM_CCMR1_OC1M;
	TIM3->CCMR1 |= (6U << TIM_CCMR1_OC1M_Pos);   // 110 = PWM mode 1
	TIM3->CCMR1 |= TIM_CCMR1_OC1PE;              // préchargement de CCR1
	TIM3->CCER  |= TIM_CCER_CC1E;                // sortie du canal activée

	/* 6. Démarrage */
	TIM3->CR1 |= TIM_CR1_ARPE;
	TIM3->EGR  = TIM_EGR_UG;                 // charge PSC/ARR/CCR
	TIM3->CR1 |= TIM_CR1_CEN;
}

void PWM_SetDuty(uint16_t duty_pourmille){   // 0 à 1000
	TIM3->CCR1 = duty_pourmille;
}
