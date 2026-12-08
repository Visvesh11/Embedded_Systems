#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#include <xc.h>
#include<stdio.h>
#include "LCD.h"

void capture();
void timer1();
//void interrupt isr();

int main()
{
    char result[50];
    unsigned int cap;
    TRISD = 0X00;
    TRISB = 0X00;
    TRISC = 0X04; // 0000 0100
    lcd_init();
    timer1();
    capture();
    cmd(0x80);
    show("CAPTURED VALUE");
    while(1)
    {
        cap = ((CCPR1H<<8)|CCPR1L);
        // CCPR1H        =           0100 1010 = 74
        // CCPR1L        =           0001 1111 = 31
        // CCPRIH<<8     = 0100 1010 0000 0000 =
        // |CCPR1L       = 0000 0000 0001 1111
        // CAP           = 0100 1010 0001 1111 = 18975
        cmd(0xc0);
        sprintf(result,"%05u",cap);
        show(result);
    }
}

void capture()
{
    CCP1CON = 0X05; // 0000 0101
    CCPR1H  = 0;
    CCPR1L  = 0;
}

void timer1()
{
    TMR1H = 0;
    TMR1L = 0;
    T1CON = 0X31;
}
