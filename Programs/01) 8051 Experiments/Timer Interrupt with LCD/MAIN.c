#include <reg51.h>
#include <stdio.h>
#include <LCD16X2.h>

void timer0_interrupt();

int ms=0,sec=0,min=0,hr=0;
char result[50];

void timer0_isr() interrupt 1
{
	TH0=0xFC; 
	TL0=0X66;
	ms++;
	if(ms>9)
	{
		sec++; ms=0;
		if(sec>59)
		{
			min++; sec=ms=0;
			if(min>59)
			{
				hr++; min=sec=ms=0;
				if(hr>11)
				{
					hr=min=sec=ms=0;
				}
			}
		}
	}
	send_cmd(0xc0);
	sprintf(result,"%02u: %02u: %02u: %2u0", hr, min, sec, ms);
	show_dat(result);
	TF0=0;
}

int main ()
	{
		IE=0X82; // 1000 0010
		lcd_init();
		send_cmd(0X80);
		show_dat("Time ");
		timer0_interrupt();
		while(1);
	}

void timer0_interrupt()
	{
		TMOD=0X01; // 0000 0001
		TH0=0xFC; 
		TL0=0X66;
		TR0=1;
	}