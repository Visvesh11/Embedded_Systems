#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#include <xc.h>

#define _XTAL_FREQ  20000000 // 20MHz => 20 X 1000 X 1000 =>20000000

#define LED PORTB

int main()
{
    TRISB=0X00;// 0000 0000
    while(1)
    {
        for(int i=0; i < 8; i++)
        {
            LED = 1<<i ; // 1111 1111
            __delay_ms(1000);
        }
    }
}
