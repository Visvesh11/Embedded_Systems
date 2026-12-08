#ifndef ADC_H_
#define ADC_H_

#include"stm32f446xx.h"
#include"stdint.h"

void ADC_INIT(void);
void START_CONVERSION(void);
uint32_t ADC_READ();


#endif
