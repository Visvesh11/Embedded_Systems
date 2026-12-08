#include <reg51.h>
#define led P0
void delay(unsigned int MS);

	void delay(unsigned int MS)
	{
		unsigned int i;
		TMOD=0X01;// 0000 0001
		TR0=1;
		for (i=0; i<MS; i++)
		{
			TH0=0XEE;
			TL0=0X00;
			while(TF0==0);
			TF0=0;
		}
		TR0=0;
	}