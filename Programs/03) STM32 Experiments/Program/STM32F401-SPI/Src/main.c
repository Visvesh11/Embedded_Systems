#include"SPI.h"

int main()
{
	uint32_t i;
	SPI1_MASTER_INIT();

	while(1)
	{
		SPI_WRITE_BYTE(0X00UL, 0X00UL, 'A');
		for(i=0;i<500000;i++);
	}
}


