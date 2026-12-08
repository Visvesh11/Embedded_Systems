#ifndef USART_H_
#define USART_H_

#include"stm32f446xx.h"
#include"stdio.h"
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
void USART2_WRITE(int dat);
static void usart2_set_baudrate(USART_TypeDef *USARTx ,uint32_t periclk, uint32_t baudrate);
static uint16_t calculate_baudrate(uint32_t periclk, uint32_t baudrate);

#endif
