#include"LCD16X2.h"

void LCD_INIT()
{
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	GPIOA->MODER = 0X155555UL;
	GPIOA->OTYPER = 0X00UL;
	GPIOA->PUPDR = 0X2AAAAAUL;
	GPIOA->ODR = 0X00UL;
	LCD_COMMAND(0X38);
	LCD_COMMAND(0X01);
	LCD_COMMAND(0X0C);
	LCD_COMMAND(0X80);
}

void LCD_COMMAND(uint8_t cmd)
{
	GPIOA->ODR = cmd<<3;
	GPIOA->ODR &= ~RS; // GPIOA->ODR = GPIOA->ODR & (~RS)
	GPIOA->ODR &= ~RW;
	GPIOA->ODR |= EN;  // GPIOA->ODR = GPIOA->ODR | (RS)
	DELAY(10);
	GPIOA->ODR &= ~EN;
}

void LCD_DATA(uint8_t data)
{
	GPIOA->ODR = data<<3;
	GPIOA->ODR |= RS;
	GPIOA->ODR &= ~RW;
	GPIOA->ODR |= EN;
	DELAY(10);
	GPIOA->ODR &= ~EN;
}

void LCD_PRINT(char *print)
{
	while(*print)
	{
		LCD_DATA(*print++);
	}
}

void DELAY(uint32_t ms)
{
	uint32_t i,j;
	for(i=0; i<ms; i++)
		for(j=0; j<16000; j++);
}


