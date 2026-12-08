#include <reg51.h>
#define led P0
void count5();

void counter_isr() interrupt 1
{
	led=~led;
	TH0=0xff;
	TL0=0XFB;
	TF0=0;
}

int main ()
	{
		IE=0X82; // 1000 0010
		led=0x00;
		count5();
		while(1);
	}

void count5()
	{
		TMOD=0X05; // 0000 0101
		TH0=0xff; 
		TL0=0XFB;
		TR0=1;
	}