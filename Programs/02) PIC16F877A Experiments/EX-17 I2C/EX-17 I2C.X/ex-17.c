
#include <xc.h>
#include "I2C.h"

int main()
{
    I2C_master_init();

    I2C_master_start();
    I2C_master_write(0xaE); //  1 0 1 0  1 1 1 0
    I2C_master_write(0x00);
    I2C_master_write(0x00);
    I2C_master_write('A');
    I2C_master_stop();

    I2C_master_start();
    I2C_master_write(0xa0); //  1 0 1 0  0 0 0 0
    I2C_master_write(0x00);
    I2C_master_write(0x00);
    I2C_master_write('H');
    I2C_master_stop();

 __delay_ms(1000);

    I2C_master_start();//start
    I2C_master_write(0xa0); // 1010 0000
    I2C_master_write(0x00);//16 bit
    I2C_master_write(0x00);//location

    I2C_master_repeated_start();//start
    I2C_master_write(0xa1);// 1010 0001
    I2C_master_read(1);//0=ack 1= nack
    I2C_master_stop();

    while(1);

}
