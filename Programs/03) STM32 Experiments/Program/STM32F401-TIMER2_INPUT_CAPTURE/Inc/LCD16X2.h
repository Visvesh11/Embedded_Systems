#ifndef LCD16X2_H_
#define LCD16X2_H_

#include"stm32f401xe.h"
#include"stdio.h"
#include"stdint.h"

#define RS     (1U<<0)
#define RW     (1U<<1)
#define EN     (1U<<2)

void LCD_INIT();
void LCD_COMMAND(uint8_t cmd);
void LCD_DATA(uint8_t data);
void LCD_PRINT(char *print);
void DELAY(uint32_t ms);

#endif
