#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = OFF
#pragma config LVP = ON
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#include <xc.h>
#define _XTAL_FREQ 20000000
#define led PORTB
#define sw RD7

int main()
{
    TRISD  = 0X80;// 1000 0000
    TRISB  = 0X00;// 0000 0000
    led = 0x00;
    while(1)
    {
        if(sw==1)
            led=0xFF;
        else
            led=0x00;
    }
}
