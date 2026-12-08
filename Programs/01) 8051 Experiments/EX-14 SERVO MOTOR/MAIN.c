#include<reg51.h>

sbit servo = P0^0;

void servo_delay(int a); // min a = 1000 and max a = 2000
void delay();

void delay()
{
	int i,j;
	for (i=0;i<5000;i++)
	for (j=0;j<100;j++);
}

void servo_delay(int a)
{
	int m;
	for(m=0;m<a;m++)
  {
		TH0=0xFE;
    TL0=0x33;
    TR0=1;
    while(TF0==0);
    TF0=0;
    TR0=0;
	}
}

int main()
{
	int i;
	P0=0x00;
	while(1)
	{
		for(i=2;i<5;i++)
		{
			servo = 1;
			servo_delay(i);
			servo = 0;
			delay();
		}
	}
}