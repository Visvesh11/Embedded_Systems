#include"INTERRUPT.h"

void EXTI0_IRQHandler();
static void exti_callback();

int main()
{
	             RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
			     GPIOA->MODER |= (0x1UL<<10U); // set PA5 as OUTPUT

			     EXTI0();
			     while(1);
}

void EXTI0_IRQHandler()
{
	if((EXTI->PR & 1U<<0)!=0)
	{
		EXTI->PR |= 1UL<<0U; // clear PR flag
		exti_callback();
	}
}

static void exti_callback()
{
	GPIOA->ODR =~ GPIO_ODR_OD5;
}
