#include"KEYPAD.h"
#include"LCD16X2.h"

int main()
{
	LCD_GPIO();
	KEYPAD_INIT();
	LCD_INIT();
	LCD_COMMAND(0x80);
	LCD_PRINT("ENTER THE KEY");
	while(1)
	{
		LCD_COMMAND(0xC0);
		ROW1();
		ROW2();
		ROW3();
		ROW4();
	}
	return 0;
}
