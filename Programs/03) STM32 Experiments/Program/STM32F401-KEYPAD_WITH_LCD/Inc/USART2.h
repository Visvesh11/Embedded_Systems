#ifndef USART2_H_
#define USART2_H_

#include"stm32f401xe.h"
#include"stdint.h"
#include"stdio.h"

void USART2_TX_RX_INIT(void);
unsigned char USART2_READ(void);
void USART2_WRITE(int dat);


#endif
