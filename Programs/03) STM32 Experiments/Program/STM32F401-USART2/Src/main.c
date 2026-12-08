#include"USART2.h"

#define GPIOAEN  (1U<<0)
#define PA5  (1U << 5)
#define LED_PIN  PA5

char key;

int main(void)
{

	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER |= (1U << 10);
	GPIOA->MODER &=~(1U << 11);

	USART2_TX_RX_INIT();

	while(1)
	{
		USART2_WRITE_WORD(" Enter the key - ");
		key = USART2_READ();
		USART2_WRITE(key);

		if ((key == '1') || (key =='a'))
		{
			GPIOA->ODR |= LED_PIN;
		}
		else
		{
			GPIOA->ODR &= ~LED_PIN;
		}
 	}
}
