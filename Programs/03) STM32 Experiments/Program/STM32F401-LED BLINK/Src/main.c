#include"stm32f401xe.h"

#define GPIOAEN  (1U<<0)
#define BUTTON   (1U<<9)

int main(void)
{
	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER |= 0X00005555UL; // 0000 0000 0000 0000 0101 0101 0101 0101
	GPIOA->PUPDR |= 0X55555555UL;

	while(1)
	{
		if(!(GPIOA->IDR & BUTTON))
		{
			GPIOA->ODR |= 0XFFUL<<0U;
		}
		else
		{
			GPIOA->ODR &= ~(0XFFUL<<0U); // 0010 0000 & 0010 0000
		}
	}
}

