#include"LCD16X2.h"
#include"TIMER2.h"

int main()
{
	char result[50];
	LCD_INIT();
	TIM2_INPUT_CAPTURE();
	LCD_COMMAND(0x80);
	LCD_PRINT("CAPTURED VALUE");

	while(1)
	{
		LCD_COMMAND(0xc0);
		sprintf(result,"%04lu",TIM2->CCR1);
		LCD_PRINT(result);
	}
}
