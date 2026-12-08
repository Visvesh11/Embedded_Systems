#include<reg51.h>
#define LED P0
void delay(unsigned int time);
int main ()
	{
		unsigned int seg[11] = {0xBF, 0x86, 0xDB, 0xCF, 0xE6, 0xED, 0xFD, 0x87, 0xFF, 0xEF, 0X00};
		int k;
		while(1)
   	 {
			for(k=0;k<11;k++)
			 {
					LED=seg[k];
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