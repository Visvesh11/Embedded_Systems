#include"TIMER2.h"

int main()
{

	RCC->AHB1ENR |= 0X1UL<<0U ;

	GPIOA->MODER |= 0X1UL<<10U;

	GPIOA->MODER |= 0X1UL<<12U;
	while(1)
	{
		GPIOA->ODR = 0X3UL<<5U;
		TIM2_COUNTER(5);

		GPIOA->ODR = 0X0UL<<5U;
		TIM2_COUNTER(5);
	}
}

