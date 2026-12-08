#include"LCD16X2.h"

int main()
{
	LCD_INIT();
	while(1)
	{
		LCD_COMMAND(0x80);
		LCD_PRINT("Visvesh");
		LCD_COMMAND(0xC0);
		LCD_PRINT("Embedded System");
		DELAY(100);
		LCD_COMMAND(0x01);
		DELAY(100);
	}
}
