#include"USART2.h"
#include"SYSTICK.h"

#define GPIOAEN  (1U<<0)
#define PA5  (1U << 5)
#define LED  PA5

int main(void)
{
	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER |= (1U << 10);
	GPIOA->MODER &=~(1U << 11);

	USART2_TX_RX_INIT();
	while(1)
	{
		printf("hello guys \n \r");
		GPIOA->ODR ^= LED;
		SYSTICKDELAYMS(2000);
	}
}
