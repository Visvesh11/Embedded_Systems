#include"SPI.h"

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
	GPIOA->AFR[0] |= 0x5UL<<28U;

	//Set Alternate Function AF5	in PA6
	GPIOA->AFR[0] |= 0x5UL<<24;

	//Set Alternate Function AF5	in PA5
	GPIOA->AFR[0] |= 0x5UL<<20;

	GPIOA->PUPDR = 0X55555555UL;
}

void SPI1_MASTER_INIT()
{
	GPIOA_INIT();
	// Enable Clock access for SPI1
	RCC->APB2ENR |= SPI1EN;

	// Select the BR[2:0] bits to define the serial clock baud rate (see SPI_CR1 register).
	SPI1->CR1 |= 0X08UL; // 0000 1000

	// Select the CPOL and CPHA bits to define one of the four relationships between the data transfer and the serial clock (see Figure 194). This step is not required when the TI mode is selected.
	// Set the DFF bit to define 8- or 16-bit data frame format
	// Configure the LSBFIRST bit in the SPI_CR1 register to define the frame format. This step is not required when the TI mode is selected.
	//If the NSS pin is required in input mode, in hardware mode, connect the NSS pin to a high-level signal during the complete byte transmit sequence. In NSS software mode,set the SSM and SSI bits in the SPI_CR1 register. If the NSS pin is required in output mode, the SSOE bit only should be set. This step is not required when the TI mode is 	selected.
	// Set the FRF bit in SPI_CR2 to select the TI protocol for serial communications.
	//SPI1->CR2 |= 1U<<4;

	// The MSTR and SPE bits must be set (they remain set only if the NSS pin is connected to a high-level signal).
	SPI1->CR1 |= MSTR;
	SPI1->CR1 |= SPE;
}

void SPI_MO(uint8_t a)
{
	SPI1->DR=a;
	while(!(SPI1->SR & (TXE)));
}

void SPI_WRITE_BYTE(uint8_t MSB, uint8_t LSB, uint8_t DATA)
{
	uint32_t i;
	SS_DISABLE();
	for(i=0;i<1000;i++);

	SS_ENABLE();
	SPI_MO(0X06UL);
	SS_DISABLE();
	for(i=0;i<1000;i++);

	SS_ENABLE();
	SPI_MO(0X02UL);
	SPI_MO(MSB);
	SPI_MO(LSB);
	SPI_MO(DATA);
	SS_DISABLE();
	for(i=0;i<1000;i++);

	SS_ENABLE();
	SPI_MO(0X04UL);
	SS_DISABLE();
}

void SS_ENABLE()
{
	GPIOA->ODR &= ~PA4;
}

void SS_DISABLE()
{
	GPIOA->ODR |= PA4;
}
