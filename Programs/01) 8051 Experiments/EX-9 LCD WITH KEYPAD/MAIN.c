#include<reg51.h>
#include<LCD16X2.h>
#include<KEYPAD.h>

int main()
	{
	lcd_init();
	send_cmd(0x80);
	show_dat("Enter the Number");
	while(1)
		{			
			send_cmd(0xC0);
			keypad();
		}
	}