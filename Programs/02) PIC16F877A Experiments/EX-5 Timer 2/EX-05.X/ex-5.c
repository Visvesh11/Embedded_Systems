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
void delay(unsigned int ms);
void timer2();
int main()
{
    TRISB=0x00;
    led=0x00;
    while(1)
    {
        led=0xff;
        delay(1000);
        led=0x00;
        delay(1000);
    }
}

void delay(unsigned int ms)
{
    unsigned int i;
    for(i=0;i<ms;i++)
    {
        timer2();
    }
}

void timer2()
{
    PR2 = 20;
    TMR2 = 0;
    T2CON = 0X7F;
    while(TMR2IF==0);
    TMR2IF=0;
    TMR2ON=0;
}
