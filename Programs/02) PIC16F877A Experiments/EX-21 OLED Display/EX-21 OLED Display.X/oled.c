#include"I2C.h"
#include"OLED.h"

void TURN_ON()
{
    I2C_master_write(oled_on); 
}

void NORMAL_DISPLAY_MODE()
{
    I2C_master_write(normal_display_mode); 
}

void SET_PAGE_MODE()
{
    I2C_master_write(page_mode0);
    I2C_master_write(page_mode1);
}

void OLED_BEGIN()
{
    TURN_ON();
    NORMAL_DISPLAY_MODE();
    SET_PAGE_MODE();
    I2C_master_write(charge_pump0); 
    I2C_master_write(charge_pump1); 
}

void WRITE_COMMAND(unsigned char command)
{
    I2C_master_start();
    I2C_master_write(OLED_ADDRESS);
    I2C_master_write(command_reg);
    I2C_master_write(command);
    I2C_master_stop();
}

void WRITE_DATA(unsigned char data)
{
    I2C_master_start();
    I2C_master_write(OLED_ADDRESS);
    I2C_master_write(command_reg);
    I2C_master_write(data); 
    I2C_master_stop();
}