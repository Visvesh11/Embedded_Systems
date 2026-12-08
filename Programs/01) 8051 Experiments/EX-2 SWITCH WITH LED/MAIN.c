#include <reg51.h>
#define led P0
sbit sw1 = P1^0;

int main ()
{
	led=0x00;
	while (1)
	{
		if(sw1==0)
		{
			led=0xff;
		}	
		else
		{
			led=0x00;
		}
	}
}