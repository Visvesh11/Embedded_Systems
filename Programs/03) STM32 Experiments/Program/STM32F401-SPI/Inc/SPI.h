#ifndef SPI_H_
#define SPI_H_

#include "stm32f401xe.h"
#include "stdint.h"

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
#define SPE     (1U<<6)

#define RXNE     (1U<<0)
#define TXE     (1U<<1)
#define BUSY     (1U<<7)

#define PA4 (1U<<4)

void GPIOA_INIT();
void SPI1_MASTER_INIT();
void SPI_MO(uint8_t a);
void SPI_MI();

void SS_ENABLE();
void SS_DISABLE();
void SPI_WRITE_BYTE(uint8_t MSB, uint8_t LSB, uint8_t DATA);


#endif /* SPI_H_ */
