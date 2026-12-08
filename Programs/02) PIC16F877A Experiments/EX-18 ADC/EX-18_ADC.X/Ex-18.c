#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = ON
#pragma config LVP = ON
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#include "xc.h"
#include"stdio.h"
#include "LCD.h"
#include "ADC.h"

int main()
{
    TRISB  = 0;
    TRISD  = 0;
    ADC_init();
    lcd_init();
    show("ADC Value");
    while(1)
    {
        cmd(0xc0);
        ADC_start();
    }
}
