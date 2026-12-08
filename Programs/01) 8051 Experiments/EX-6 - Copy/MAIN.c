#include<reg51.h>
#define LED P0

sbit seg1=P2^0;
sbit seg2=P2^1;

void delay(unsigned int time);
int main ()
	{
		int i,j,k;
		unsigned int seg [10] = {0xBF, 0x86, 0xDB, 0xCF, 0xE6, 0xED, 0xFD, 0x87, 0xFF, 0xEF};
		while(1)
   	 {
			 /*
			 seg1=0;seg2=1;
			 LED = seg[5];
			 delay(10);
			 
			 seg1=1;seg2=0;
			 LED = seg[4];
			 delay(10);
			 */
			 for(i=0; i<10; i++)
			 {
				 for(j=0; j<10; j++)
				 {
					 for(k=0; k<10; k++)
					 {
						 seg1=0;seg2=1;
			       LED = seg[i];
			       delay(50);
						 
						 seg1=1;seg2=0;
			       LED = seg[j];
			       delay(50);
					 }
				 }
			 }
	}}
		
void delay(unsigned int time)
 {
	unsigned int i;
	TMOD=0X01;
	for (i=0; i<time; i++)
	 {
		 TH0=0XFC;
		 TL0=0X66;
		 TR0=1;
		 while(TF0==0);
		 TF0=0;
		 TR0=0;
	 }
 }