#ifndef USART2_H_
#define USART2_H_

#include"stm32f446xx.h"
#include"stdint.h"
#include"stdio.h"

void USART2_TX_RX_INTERRUPT(void);
void USART2_TX_INIT(void);
void USART2_TX_RX_INIT(void);
unsigned char USART2_READ(void);
void USART2_WRITE(int dat);
void DMA1_STREAM6_INIT(uint32_t src, uint32_t dis, uint32_t len);

#define SR_RXNE  (1U<<5)

#define HISR_TCIF6  (1U<<21)
#define HIFCR_CTCIF6  (1U<<21)

#endif /* USART2_H_ */
