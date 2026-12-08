#include"USART2.h"
#include"stdint.h"

#define GPIOAEN  (1U<<0)
#define USART2EN (1U<<17)

#define CR1_TE  (1U<<3)
#define CR1_RE  (1U<<2)

#define CR1_UE  (1U<<13)
#define SR_TXE  (1U<<7)
#define CR1_RXNEIE  (1U<<5)

#define DMA1EN (1U<<21)

#define SYS_FREQ  16000000
#define APB1CLK  SYS_FREQ

#define USART_BAUDRATE  115200

static void usart2_set_baudrate(USART_TypeDef *USARTx ,uint32_t periclk, uint32_t baudrate);
static uint16_t calculate_baudrate(uint32_t periclk, uint32_t baudrate);
void USART2_WRITE(int dat);
unsigned char USART2_READ(void);

int __io_putchar(int dat)
{
	USART2_WRITE(dat);
	return dat;
}

void DMA1_STREAM6_INIT(uint32_t src, uint32_t dis, uint32_t len)
{
	/* Enable clock access for DMA */
	RCC->AHB1ENR |= DMA1EN;

	/* Disable DMA1 stream 6 */
	DMA1_Stream6->CR &=~ (1U<<0);

	/* wait until DMA1 stream6 is disabled*/
	while(DMA1_Stream6->CR & (1U<<0));

	/* Clear all interrupt flags of stream 6 */
	DMA1->HIFCR |= (1U<<16);
	DMA1->HIFCR |= (1U<<18);
	DMA1->HIFCR |= (1U<<19);
	DMA1->HIFCR |= (1U<<20);
	DMA1->HIFCR |= (1U<<21);

	/* Set the destination buffer */
	DMA1_Stream6->PAR = dis;

	/* Set the source buffer */
	DMA1_Stream6->M0AR = src;

	/* Select length */
	DMA1_Stream6->NDTR = len;

	/* Select stream 6 channel 4 */
	DMA1_Stream6->CR |= (1U<<27);
	DMA1_Stream6->CR &= ~(1U<<26);
	DMA1_Stream6->CR &= ~(1U<<25);

	/* Enable memory increment */
	DMA1_Stream6->CR |= (1U<<10);

	/* Configure Transfer direction */
	DMA1_Stream6->CR |= (1U<<6);

	/* Enable DMA transfer complete interrupt */
	DMA1_Stream6->CR |= (1U<<4);

	/* Enable Direct mode and disable FIFO */
	DMA1_Stream6->FCR = 0;

	/* Enable DMA1 stream 6 */
	DMA1_Stream6->CR |= (1U<<0);

	/* Enable Usart2 Transmitter DMA*/
	USART2->CR3 = (1U<<7);

	/* Enable DMA interrupt in NVIC*/
	NVIC_EnableIRQ(DMA1_Stream6_IRQn);
}

void USART2_TX_RX_INIT(void)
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

	/* 4. Set PA3 to alternate function mode */
	GPIOA->MODER &=~(1U<<6);
	GPIOA->MODER |= (1U<<7);

	/* 5. Set PA3 alternate function type to USART2_RX - AF7  */
	GPIOA->AFR[0] |=(1U<<12);
	GPIOA->AFR[0] |=(1U<<13);
	GPIOA->AFR[0] |=(1U<<14);
	GPIOA->AFR[0] &=~(1U<<15);

	/******Configure USART2 module******/
	/* 6. Enable clock access to USART2 */
	RCC->APB1ENR |= USART2EN;

	/* 7. Configure Baud rate */
	usart2_set_baudrate(USART2 , APB1CLK, USART_BAUDRATE);

	/* 8. Configure Transfer direction */
	USART2->CR1 |= CR1_TE;

	/* 9. Enable USART module  */
	USART2->CR1 |= CR1_UE;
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
	/* 6. Enable clock access to USART2 */
	RCC->APB1ENR |= USART2EN;

	/* 7. Configure Baud rate */
	usart2_set_baudrate(USART2 , APB1CLK, USART_BAUDRATE);

	/* 8. Configure Transfer direction */
	USART2->CR1 |= CR1_TE;

	/* 9. Enable USART module  */
	USART2->CR1 |= CR1_UE;
}

unsigned char USART2_READ(void)
{
	/* 1. Make sure Receive data register is not empty */
	while( ! (USART2->SR & SR_RXNE) );

	/* 2. Read data register */
	return USART2->DR;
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

void USART2_TX_RX_INTERRUPT(void)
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

	/* 4. Set PA3 to alternate function mode */
	GPIOA->MODER &=~(1U<<6);
	GPIOA->MODER |= (1U<<7);

	/* 5. Set PA3 alternate function type to USART2_TX - AF7  */
	GPIOA->AFR[0] |=(1U<<12);
	GPIOA->AFR[0] |=(1U<<13);
	GPIOA->AFR[0] |=(1U<<14);
	GPIOA->AFR[0] &=~(1U<<15);

	/******Configure USART2 module******/
	/* 6. Enable clock access to USART2 */
	RCC->APB1ENR |= USART2EN;

	/* 7. Configure Baud rate */
	usart2_set_baudrate(USART2 , APB1CLK, USART_BAUDRATE);

	/* 8. Configure Transfer direction */
	USART2->CR1 |= (CR1_TE | CR1_RE);

	/* 9. Enable RX interrupt*/
	USART2->CR1 |= CR1_RXNEIE;

	/* 10. Enable USART2 Interrupt in NVIC*/
	NVIC_EnableIRQ(USART2_IRQn);

	/* 11. Enable USART module  */
	USART2->CR1 |= CR1_UE;
}
