#include"ADC.h"

#define GPIOAEN            (1U<<0)
#define ADC1EN              (1U<<8)
#define ADC_IN1             (1U<<0)
#define ADC_SEQ_LEN    (0X00UL)
#define ADON                  (1U<<0)
#define SWSTART             (1U<<30)
#define SR_EOC               (1U<<1)
#define CR2_CONT          (1U<<1)

void ADC_INIT(void) // ADC 1 IN 1
{
	/* Configure the ADC GPIO pin */
	/* Enable clock access to GPIOA */
	RCC->AHB1ENR |= GPIOAEN;
	/* Set the mode of PA1 to Analog */
	GPIOA->MODER |= (1U<<2);
	GPIOA->MODER |= (1U<<3);

	/* Configure the ADC module */
	/* Enable clock access to ADC */
	RCC->APB2ENR |= ADC1EN;
	/* Configure ADC parameters */
	/* Conversion sequence start */
	ADC1->SQR3 = ADC_IN1;
	/* Conversion sequence length */
    ADC1->SQR1 = ADC_SEQ_LEN;
	/* Enable ADC module */
    ADC1->CR2 |= ADON;
}

void START_CONVERSION(void)
{
	ADC1->CR2 |= CR2_CONT;
	/* Start conversion with software or external inputs */
	ADC1->CR2 |= SWSTART;
}

uint32_t ADC_READ()
{
	/* Wait conversion to be complete */
	while(!(ADC1->SR & SR_EOC));

	return ADC1->DR;
}
