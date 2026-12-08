#include<reg51.h>
#include<LCD16X2.h>
		
int main()
	{
		lcd_init();
		while(1)
		{
			send_cmd(0x80);
			show_dat("HELLO WELCOME");
			send_cmd(0xc0);
			show_dat("KASHIKA RAMESH");
			lcd_delay(1000);
			send_cmd(0x01);
			lcd_delay(1000);
		}
	}