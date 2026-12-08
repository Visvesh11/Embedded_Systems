#include"KEYPAD.h"

void KEYPAD_INIT()
{
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
	GPIOB->MODER = 0X55UL;
	GPIOB->OTYPER = 0X00UL;
	GPIOB->PUPDR = 0X5555UL;
}

void ROW1()
{
	GPIOB->ODR = ( R2 | R3 | R4 );
	GPIOB->ODR &= ~R1;

	if(!(GPIOB->IDR & C1))
		{
		LCD_DATA('7');
		while(!(GPIOB->IDR & C1));
		}
	else if(!(GPIOB->IDR & C2))
		{
		LCD_DATA('8');
		while(!(GPIOB->IDR & C2));
		}
	else if(!(GPIOB->IDR & C3))
		{
		LCD_DATA('9');
		while(!(GPIOB->IDR & C3));
		}
	else if(!(GPIOB->IDR & C4))
		{
		LCD_DATA('/');
		while(!(GPIOB->IDR & C4));
		}
}

void ROW2()
{

	GPIOB->ODR = ( R1 | R3 | R4 );
	GPIOB->ODR &= ~R2;

	if(!(GPIOB->IDR & C1))
		{
		LCD_DATA('4');
		while(!(GPIOB->IDR & C1));
		}
	else if(!(GPIOB->IDR & C2))
		{
		LCD_DATA('5');
		while(!(GPIOB->IDR & C2));
		}
	else if(!(GPIOB->IDR & C3))
		{
		LCD_DATA('6');
		while(!(GPIOB->IDR & C3));
		}
	else if(!(GPIOB->IDR & C4))
		{
		LCD_DATA('*');
		while(!(GPIOB->IDR & C4));
		}
}

void ROW3()
{
	GPIOB->ODR = ( R1 | R2 | R4 );
	GPIOB->ODR &= ~R3;

	if(!(GPIOB->IDR & C1))
		{
		LCD_DATA('1');
		while(!(GPIOB->IDR & C1));
		}
	else if(!(GPIOB->IDR & C2))
		{
		LCD_DATA('2');
		while(!(GPIOB->IDR & C2));
		}
	else if(!(GPIOB->IDR & C3))
		{
		LCD_DATA('3');
		while(!(GPIOB->IDR & C3));
		}
	else if(!(GPIOB->IDR & C4))
		{
		LCD_DATA('-');
		while(!(GPIOB->IDR & C4));
		}
}

void ROW4()
{
	GPIOB->ODR = ( R1 | R2 | R3 );
	GPIOB->ODR &= ~R4;

	if(!(GPIOB->IDR & C1))
		{
		LCD_COMMAND(0X01);
		LCD_COMMAND(0x80);
		LCD_PRINT("ENTER THE KEY");
		while(!(GPIOB->IDR & C1));
		}
	else if(!(GPIOB->IDR & C2))
		{
		LCD_DATA('0');
		while(!(GPIOB->IDR & C2));
		}
	else if(!(GPIOB->IDR & C3))
		{
		LCD_DATA('=');
		while(!(GPIOB->IDR & C3));
		}
	else if(!(GPIOB->IDR & C4))
		{
		LCD_DATA('+');
		while(!(GPIOB->IDR & C4));
		}
}

