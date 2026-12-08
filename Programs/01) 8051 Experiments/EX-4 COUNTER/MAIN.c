#include <reg51.h>
#define led P0
void count5();

int main ()
	{
		led=0x0f;
		while (1)
			{
				count5();
				led= ~led;
			}
	}

void count5()
	{
		TMOD=0X05; // 0000 0101
		TH0=0XFF;     TL0=0XFB;
		TR0=1;
		while(TF0==0);
		TF0=0;
		TR0=0;
	}