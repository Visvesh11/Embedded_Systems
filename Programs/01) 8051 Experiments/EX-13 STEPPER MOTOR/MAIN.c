#include<reg51.h>

sbit step1 = P0^0;
sbit step2 = P0^1;
sbit step3 = P0^2;
sbit step4 = P0^3;

void us_delay();

void us_delay()
{
	int i;
	for(i=0;i<500;i++);
}

int main()
{
	P0=0x00;
	while(1)
	{
		step1=1; step2=0; step3=0; step4=0;
		us_delay();
		
		step1=1; step2=1; step3=0; step4=0;
		us_delay();
		
		step1=0; step2=1; step3=0; step4=0;
		us_delay();
		
		step1=0; step2=1; step3=1; step4=0;
		us_delay();
		
		step1=0; step2=0; step3=1; step4=0;
		us_delay();
		
		step1=0; step2=0; step3=1; step4=1;
		us_delay();
		
		step1=0; step2=0; step3=0; step4=1;
		us_delay();
		
		step1=1; step2=0; step3=0; step4=1;
		us_delay();
	}
}