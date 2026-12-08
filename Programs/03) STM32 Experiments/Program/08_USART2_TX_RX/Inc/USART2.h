#ifndef USART2_H_
#define USART2_H_

#include"stm32f446xx.h"
#include"stdint.h"
#include"stdio.h"


#define GPIOAEN  (1U<<0)
#define USART2EN (1U<<17)

#define CR1_TE  (1U<<3)
#define CR1_RE  (1U<<2)

#define CR1_UE  (1U<<13)
#define SR_TXE  (1U<<7)
#define SR_RXNE  (1U<<5)


#define SYS_FREQ  16000000
#define APB1CLK  SYS_FREQ

#define USART_BAUDRATE  115200

void USART2_TX_RX_INIT(void);
void USART2_WRITE(int dat);
unsigned char USART2_READ(void);
static void usart2_set_baudrate(USART_TypeDef *USARTx ,uint32_t periclk, uint32_t baudrate);
static uint16_t calculate_baudrate(uint32_t periclk, uint32_t baudrate);

#endif /* USART2_H_ */
