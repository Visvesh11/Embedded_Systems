#include"EXTI.h"
#include"USART2.h"

#define GPIOAEN  (1U<<0)
#define PA5  (1U << 5)
#define LED_PIN  PA5

static void USART_callback();
char key;



int main(void)
{

	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER |= (1U << 10);
	GPIOA->MODER &=~(1U << 11);

	USART2_RX_INTERRUPT();

	while(1);
}

static void USART_callback()
{
	key = USART2->DR;
			if ((key == '1') || (key =='a'))
					{
						GPIOA->ODR |= LED_PIN;
					}
					else
					{
						GPIOA->ODR &= ~LED_PIN;
					}
}

void USART2_IRQHandler(void)
{
	if(USART2->SR & SR_RXNE)
	{
		USART_callback();
	}
}
