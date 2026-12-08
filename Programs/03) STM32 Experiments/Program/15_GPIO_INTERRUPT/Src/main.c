#include"EXTI.h"
#include"USART2.h"

#define GPIOAEN  (1U<<0)
#define PA5  (1U << 5)
#define LED_PIN  PA5

static void exti_callback();

int main(void)
{
	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER |= (1U << 10);
	GPIOA->MODER &=~(1U << 11);

	USART2_TX_RX_INIT();
	PC13_EXTI_INIT();
	printf("Button not Pressed........\n\r");
	while(1);
}

static void exti_callback()
{
	printf("Button Pressed........\n\r");
	GPIOA->ODR ^= LED_PIN;
}

void EXTI15_10_IRQHandler()
{
	if((EXTI->PR & LINE13)!=0)
	{
		/* clear PR flag */
		EXTI->PR |= LINE13;

		exti_callback();
	}
}
