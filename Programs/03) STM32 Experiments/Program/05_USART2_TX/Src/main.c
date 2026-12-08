#include"stm32f446xx.h"
#include"stdint.h"

#define GPIOAEN  (1U<<0)
#define USART2EN (1U<<17)

#define CR1_TE  (1U<<3)
#define CR1_UE  (1U<<13)
#define SR_TXE  (1U<<7)

#define SYS_FREQ  16000000
#define APB1CLK  SYS_FREQ

#define USART_BAUDRATE  115200

void USART2_TX_INIT(void);
static void usart2_set_baudrate(USART_TypeDef *USARTx ,uint32_t periclk, uint32_t baudrate);
static uint16_t calculate_baudrate(uint32_t periclk, uint32_t baudrate);
void USART2_WRITE(int dat);

int main(void)
{
	USART2_TX_INIT();

	while(1)
	{
		USART2_WRITE('F');
		USART2_WRITE('R');
		USART2_WRITE('I');
		USART2_WRITE('E');
		USART2_WRITE('N');
		USART2_WRITE('D');
		USART2_WRITE(' ');

 	}
}

void USART2_TX_INIT(void)
{
	/******Configure USART2 GPIO pins******/

	/* 1. Enable clock Access*/
	RCC->AHB1ENR |= GPIOAEN;

	/* 2. Set PA2 to alternate function mode */
	GPIOA->MODER &=~(1U<<4);
	GPIOA->MODER |= (1U<<5);

	/* 3. Set PA2 alternate function type to USART2_TX - AF7  */
	GPIOA->AFR[0] |=(1U<<8);
	GPIOA->AFR[0] |=(1U<<9);
	GPIOA->AFR[0] |=(1U<<10);
	GPIOA->AFR[0] &=~(1U<<11);

	/******Configure USART2 module******/

	/* 4. Enable clock access to USART2 */
	RCC->APB1ENR |= USART2EN;

	/* 5. Configure Baud rate */
	usart2_set_baudrate(USART2 , APB1CLK, USART_BAUDRATE);

	/* 6. Configure Transfer direction */
	USART2->CR1 |= CR1_TE;

	/* 7. Enable USART module  */
	USART2->CR1 |= CR1_UE;
}

void USART2_WRITE(int dat)
{
	/* 1. Make sure Transmit data register is empty */
	while( ! (USART2->SR & SR_TXE) );

	/* 2. Write to transmit data register */
	USART2->DR  =  (dat & 0xff) ;
}

static void usart2_set_baudrate(USART_TypeDef *USARTx ,uint32_t periclk, uint32_t baudrate)
{
	USARTx->BRR = calculate_baudrate(periclk, baudrate);
}

static uint16_t calculate_baudrate(uint32_t periclk, uint32_t baudrate)
{
	return( ( periclk + ( baudrate / 2U )) / baudrate );
}
