#ifndef TIMER_H_
#define TIMER_H_

#include"stm32f446xx.h"

void TIM2_1HZ_INIT();
void TIM2_PA5_OUTPUT_COMPARE();
void TIM3_PA6_INPUT_CAPTURE();

#define SR_UIF  (1U<<0)
#define SR_CC1IF  (1U<<1)

#endif
