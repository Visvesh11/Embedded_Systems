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
void timer1();
int main()
{
    TRISB=0x00;
    led=0x00;
    while(1)
    {
        led=0xff;
        timer1();
        led=0x00;
        timer1();
    }
}

void timer1()
{
    TMR1H = 0xFF ;
    TMR1L = 0xFB ;
    T1CON=0X0B; // 0000 1011
    while(TMR1IF==0);
    TMR1IF=0;
    TMR1ON=0;
}
