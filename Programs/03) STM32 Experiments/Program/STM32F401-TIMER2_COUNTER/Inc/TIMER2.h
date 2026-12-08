#ifndef TIMER2_H_
#define TIMER2_H_

#include"stm32f401xe.h"
#include"stdint.h"

void TIM2_DELAY(uint32_t ms);
void TIM2_COUNTER(uint32_t ms);
void TIM2_INPUT_CAPTURE();
void TIMER2_OUTPUT_COMPARE();
void TIMER2_PWM();
void TIMER2_PWM_DECREMENT();
void TIMER2_PWM_INCREMENT();


#endif
