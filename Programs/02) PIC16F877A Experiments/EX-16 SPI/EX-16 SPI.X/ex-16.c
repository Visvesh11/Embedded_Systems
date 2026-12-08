#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#include <xc.h>
#include "SPI.h"

int main()
{
    SPI_Master_init();

    SPI_write_byte(0x00, 0xfe, 'H');
    __delay_ms(1000);
    SPI_write_page(0x00, 0x00);
    __delay_ms(1000);
    SPI_read_byte(0x00, 0x00);
    __delay_ms(1000);
    while(1);
}

