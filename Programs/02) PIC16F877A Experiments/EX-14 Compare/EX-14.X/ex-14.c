#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#include <xc.h>
#include"CCP1.h"

int main()
{
    TRISC = 0x00;
    PORTC = 0x00;
    while(1)
    {
        compare_set();
        __delay_ms(1000);

        compare_reset();
        __delay_ms(1000);
    }
}
