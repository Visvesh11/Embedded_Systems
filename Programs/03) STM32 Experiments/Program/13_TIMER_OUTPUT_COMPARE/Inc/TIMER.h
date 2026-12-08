#ifndef TIMER_H_
#define TIMER_H_

#include"stm32f446xx.h"

void TIM2_1HZ_INIT();
void TIM2_PA5_OUTPUT_COMPARE();

#define SR_UIF  (1U<<0)

#endif
