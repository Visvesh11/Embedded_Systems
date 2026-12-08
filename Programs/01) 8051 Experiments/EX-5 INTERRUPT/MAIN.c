#include <reg51.h>
sbit led1=P0^0;
sbit led2=P0^1;
void delay();
void ISR_ex0();

// INT0 = 0
// INT1 = 2

void ISR_ex0() interrupt 0
	{
		led1 = ~led1;
		delay();
		led1 = ~led1;
		delay();
		
		led1 = ~led1;
		delay();
		led1 = ~led1;
		delay();
	}

int main ()
	{
		P0=0;
		IE=0x81;// 1000 0001 
	  IT0=0;
		
		while(1)
			{
				led2 = ~led2;
				delay();
			}
	}
	
void delay()
{
	unsigned int i,j;
	for (i=0; i<1000; i++)
	for (j=0; j<100; j++);	
}