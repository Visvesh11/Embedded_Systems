#include"stm32f446xx.h"

#define GPIOAEN  (1U<<0)
#define GPIOCEN  (1U<<2)

#define PC13  (1U<<13)
#define BUTTON  PC13

#define PIN5  (1U<<5)
#define LED  PIN5

int main(void)
{
	RCC->AHB1ENR |= GPIOAEN;
	RCC->AHB1ENR |= GPIOCEN;

	GPIOA->MODER |= (1U << 10);
	GPIOA->MODER &=~(1U << 11);

	GPIOC->MODER &=~(1U << 26);
	GPIOC->MODER &=~(1U << 27);

	while(1)
	{
		if(GPIOC->IDR & BUTTON)
		{
		GPIOA->BSRR = LED;
		}
		else
		{
		GPIOA->BSRR = (1U<<21);
		}
	}
}
