#include"SPI.h"

#define GPIOAEN     (1U<<0)

#define SPI1EN     (1U<<12)
#define BR2     (1U<<5)
#define BR1     (1U<<4)
#define BR0     (1U<<3)
#define CPOL     (1U<<1)
#define CPHA     (1U<<0)
#define RXONLY     (1U<<10)
#define LSBFIRST     (1U<<7)
#define MSTR     (1U<<2)
#define DFF     (1U<<11)
#define SPE     (1U<<2)

#define RXNE     (1U<<0)
#define TXE     (1U<<1)
#define BUSY     (1U<<7)

void GPIOA_INIT()
{
	// Enable Clock Access for GPIOA
	RCC->AHB1ENR |= GPIOAEN;

	// Set P7 as alternate function mode
	GPIOA->MODER |= (1U<<15);
	GPIOA->MODER &= ~(1U<<14);

	// Set P6 as alternate function mode
	GPIOA->MODER |= (1U<<13);
	GPIOA->MODER &= ~(1U<<12);

	// Set P5 as alternate function mode
	GPIOA->MODER |= (1U<<11);
	GPIOA->MODER &= ~(1U<<10);

	// Set P4 as OUTPUT mode
	GPIOA->MODER &= ~(1U<<9);
	GPIOA->MODER |= (1U<<8);

	//Set Alternate Function AF5	in PA7
	GPIOA->AFR[0] &= ~(1U<<31);
	GPIOA->AFR[0] |= (1U<<30);
	GPIOA->AFR[0] &= ~(1U<<29);
	GPIOA->AFR[0] |= (1U<<28);

	//Set Alternate Function AF5	in PA6
	GPIOA->AFR[0] &= ~(1U<<27);
	GPIOA->AFR[0] |= (1U<<26);
	GPIOA->AFR[0] &= ~(1U<<25);
	GPIOA->AFR[0] |= (1U<<24);

	//Set Alternate Function AF5	in PA5
	GPIOA->AFR[0] &= ~(1U<<23);
	GPIOA->AFR[0] |= (1U<<22);
	GPIOA->AFR[0] &= ~(1U<<21);
	GPIOA->AFR[0] |= (1U<<20);

	GPIOA->PUPDR = 0X55555555UL;
}

void SPI1_MASTER_INIT()
{
	GPIOA_INIT();
	// Enable Clock access for SPI1
	RCC->APB2ENR |= SPI1EN;

	// Set Baud rate control fpclk/4
	SPI1->CR1 &= ~BR2;
	SPI1->CR1 &= ~BR1;
	SPI1->CR1 |= BR0;

	// Set CPOL = 1 and CPHA =1
	SPI1->CR1 |= CPOL;
	SPI1->CR1 |= CPHA;

	// Enable Full Duplex mode
	SPI1->CR1 &= ~RXONLY;

	// Set MSB first
	SPI1->CR1 &= ~LSBFIRST;

	// Set mode to Master
	SPI1->CR1 |= MSTR;

	// Set 8-bit data mode
	SPI1->CR1 &= DFF;

	// Enable SPI module
	SPI1->CR1 |= SPE;

}

void SPI_MO(uint32_t a)
{
	while(!(SPI1->SR & (TXE)));

	SPI1->DR=a;

	while(!(SPI1->SR & (TXE)));

	while(!(SPI1->SR & (BUSY)));
}

unsigned char SPI_MI()
{
	SPI1->DR = 0;
	while(!(SPI1->SR & (RXNE)));
	return SPI1->DR;
}
