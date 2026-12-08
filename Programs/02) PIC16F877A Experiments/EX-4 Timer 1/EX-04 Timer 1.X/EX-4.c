#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#include <xc.h>
#define _XTAL_FREQ 20000000
#define led PORTB
void delay(unsigned int ms);
void timer1();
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
        timer1();
    }
}

void timer1()
{
    TMR1 = 64911;
    T1CON=0X31;//0011 0001
    while(TMR1IF==0);
    TMR1IF=0;
    TMR1ON=0;
}
