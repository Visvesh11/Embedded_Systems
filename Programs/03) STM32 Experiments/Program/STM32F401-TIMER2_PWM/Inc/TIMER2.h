/*
 * TIMER2.h
 *
 *  Created on: Apr 25, 2024
 *      Author: wwwvi
 */

#ifndef TIMER2_H_
#define TIMER2_H_

#include"stm32f401xe.h"
#include"stdint.h"

void TIM2_INPUT_CAPTURE();
void TIMER2_OUTPUT_COMPARE();
void TIMER2_PWM();
void TIMER2_PWM_DECREMENT();
void TIMER2_PWM_INCREMENT();

#endif /* TIMER2_H_ */
