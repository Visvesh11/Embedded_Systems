#ifndef SPI_H_
#define SPI_H_

#include "stm32f401xe.h"
#include "stdint.h"
void GPIOA_INIT();
void SPI1_MASTER_INIT();
void SPI_MO(uint32_t a);
unsigned char SPI_MI();

#endif /* SPI_H_ */
