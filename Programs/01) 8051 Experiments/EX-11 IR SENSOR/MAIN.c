#include <reg51.h>
#define led P0
sbit IR = P1^0;
unsigned int seg[11] = {0x40, 0x79, 0x24, 0x30, 0x19, 0x12, 0x02, 0x78, 0x00, 0x10, 0XFF};
int main ()
	{
		int i;
		led=0x00;
		while (1)
			{
				for(i=0;i<11;i++)
				{
					while(IR==0);
					while(IR==1)
					{
						led = seg[i];
					}
				}
			}
	}
