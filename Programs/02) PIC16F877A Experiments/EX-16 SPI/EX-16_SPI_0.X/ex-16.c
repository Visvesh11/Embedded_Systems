#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = OFF
#pragma config LVP = ON
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#include <xc.h>
#include "SPI.h"

int main()
{
    
    SPI_MASTER_INIT();
    
    SS1 = 0;
    SPI_MTX('A');
    __delay_ms(10);
    SS1 = 1;
    
    SS2 = 0;
    SPI_MTX('B');
    __delay_ms(10);
    SS2 = 1;
    
    while(1);
}

