#ifndef USART2_H_
#define USART2_H_

#include"stm32f446xx.h"
#include"stdint.h"
#include"stdio.h"

void USART2_RX_INTERRUPT(void);
void USART2_TX_RX_INIT(void);
unsigned char USART2_READ(void);
void USART2_WRITE(int dat);

#define SR_RXNE  (1U<<5)

#endif /* USART2_H_ */
