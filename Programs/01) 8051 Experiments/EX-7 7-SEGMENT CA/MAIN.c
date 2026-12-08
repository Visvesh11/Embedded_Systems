#include<reg51.h>
#define led P0

void delay(unsigned int time);

int main ()
	{
		unsigned int seg [10] = {0x40, 0x79, 0x24, 0x30, 0x19, 0x12, 0x02, 0x78, 0x00, 0x10};
		int k;
		while(1)
   	 {
			for(k=0;k<11;k++)
			 {
					led=seg[k];
					delay(1000);
			 }
		 }
	}
		
void delay(unsigned int time)
 {
	int i,j;
	for(i=0;i<time;i++)
		for(j=0;j<100;j++);
 }
