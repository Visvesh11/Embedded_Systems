#include"EXTI.h"
#include"USART2.h"

#define GPIOAEN  (1U<<0)
#define PA5  (1U << 5)
#define LED_PIN  PA5

static void usart_callback(void);

int main(void)
{
	char message[31] = "Hello from STM32 DMA \n\r";

	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER |= (1U << 10);
	GPIOA->MODER &=~(1U << 11);

	USART2_TX_INIT();
	DMA1_STREAM6_INIT((uint32_t)message, (uint32_t)&USART2->DR, 31);
	while(1)
	{
		GPIOA->ODR |= LED_PIN;
		for(int i=0; i<1000000; i++);
	}
}

static void usart_callback(void)
{
	GPIOA->ODR &=~ LED_PIN;
}

void DMA1_Stream6_IRQHandler(void)
{
	/* Check for transfer complete interrupt */
	if(DMA1->HISR & HISR_TCIF6)
	{
		/* Clear flag */
		DMA1->HIFCR |= HIFCR_CTCIF6;

		/* Do Something */
		usart_callback();
	}
}
