#ifndef USART2_H_
#define USART2_H_

#include"stm32f401xe.h"
#include"stdint.h"
#include"stdio.h"

void USART2_TX_RX_INIT(void);
static void usart2_set_baudrate(USART_TypeDef *USARTx ,uint32_t periclk, uint32_t baudrate);
static uint16_t calculate_baudrate(uint32_t periclk, uint32_t baudrate);
void USART2_WRITE(char dat);
void USART2_WRITE_WORD(char *s);
unsigned char USART2_READ();


#endif
