#include"stm32f401xe.h"

int main()
{
	unsigned int cc[11]={0xBF,0x86,0xDB,0xCF,0xE6,0xED,0xFD,0x87,0xFF,0xEF,0X00};
	unsigned int i,j;

	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN ;

	GPIOA->MODER |= 0x5555UL; //0101 0101 0101 0101

	while(1)
	{
		for(j=0;j<11;j++)
		{
			GPIOA->ODR = cc[j]; // 110000
			for(i=0;i<1000000;i++);
		}

	}
}
