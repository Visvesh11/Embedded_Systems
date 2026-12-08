#ifndef ADC1_H_
#define ADC1_H_

#include"stm32f401xe.h"
#include"stdio.h"

void ADC1_INIT();
void ADC1_START();
uint16_t ADC1_READ();

#endif /* ADC1_H_ */
