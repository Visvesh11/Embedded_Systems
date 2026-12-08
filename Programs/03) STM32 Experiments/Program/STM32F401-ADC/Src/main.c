#include"ADC1.h"
#include"LCD16X2.h"

int main(void)
{
	char result[50];
	unsigned int sensor;
	ADC_INIT();
	LCD_INIT();
	LCD_COMMAND(0x80);
	LCD_PRINT("ADC value");

	while(1)
	{
		LCD_COMMAND(0xC0);
		START_CONVERSION();
		sensor |= ADC_READ();
		sprintf(result,"%u",sensor);
		LCD_PRINT(result);
		for(int i =0; i<1000000; i++);
	}
}
