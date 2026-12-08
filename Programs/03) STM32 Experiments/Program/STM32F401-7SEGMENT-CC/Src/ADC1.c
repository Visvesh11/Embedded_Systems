#include"ADC1.h"

void ADC1_INIT()
{
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
	GPIOB->MODER |= GPIO_MODER_MODER0;

	RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
	ADC1->CR2 |= 0;
	ADC1->CR2 |= ADC_CR2_ADON;
	ADC1->SQR2 = ADC_SQR2_SQ8_0;
	ADC1->CR2 |= ADC_CR2_ADON;
}

void ADC1_START()
{
	ADC1->CR2 |= ADC_CR2_SWSTART;
}

uint16_t ADC1_READ()
{
	uint16_t adc_value;
	while(!(ADC1->SR & ADC_SR_EOC));
	adc_value = ADC1->DR;
	return adc_value;
}
