#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#include <xc.h>
#include"KEYPAD.h"

void main()
{
    TRISB=0x00;
    TRISD=0x0F;
    TRISC=0x00;
    lcd_init();
    cmd(0x80);
    while(1)
    {
        keypad();
    }
}
