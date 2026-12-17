#ifndef TIMER__H_
#define TIMER__H_

void SYSTICK_Init(void);
void SYSTICK_Delay(uint32_t Delay);
uint32_t SYSTICK_Get(void);

void DWT_Init(void);
void DWT_Delay(uint32_t _us);
void TIM2_Init(void);
void delay_us(uint32_t micro);
void PWM_Init(void);
void PWM_SetDuty (uint16_t duty_pourmille);

#endif
