#include <reg51.h>
#define led P0

void delay(int ms);

int main()
	{
		led=0x00; // 0000 0000
		while(1)
			{
				delay(1000);
				led=0xf0; // 1111 0000
				delay(1000);
				led=0x00; // 0000 0000
			}
	}
	
void delay(int ms)
{
	int i,j;
	for(i=0;i<ms;i++)
	{
		for(j=0;j<100;j++)
		{
		}
	}
}