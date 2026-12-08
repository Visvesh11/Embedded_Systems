#include"I2C.h"
#include"LCD16X2.h"

int main()
{

	uint8_t read_data;
	I2C_CONFIGURATION();
	LCD_INIT();
	WRITE_TO_EEPROM(0X0000, 'B');
	LCD_PRINT("HELLO");
	DELAY(100);
	read_data = READ_FROM_EEPROM(0x0000);
	LCD_DATA(read_data);
	while(1);
}
