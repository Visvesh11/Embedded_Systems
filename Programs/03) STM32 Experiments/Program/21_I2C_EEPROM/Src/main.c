#include"I2C.h"

int main()
{
	uint8_t read_data;

	I2C_CONFIGURATION();

	WRITE_TO_EEPROM(0X1FFF, 'g');

	read_data = READ_FROM_EEPROM(0x0000);

	WRITE_TO_EEPROM(0X0000, read_data);

	while(1);
	return 0;
}
