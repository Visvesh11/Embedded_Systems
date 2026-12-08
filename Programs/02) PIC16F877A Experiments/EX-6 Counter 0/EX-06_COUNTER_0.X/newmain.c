#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#include <xc.h>

#define led PORTB

void delay(int cnt);

int main()
{
    TRISA=0X10; // 0001 0000
    TRISB=0x00;
    led=0x00;

    while(1)
    {
        led=0xff;
        delay(10);
        led=0x00;
        delay(5);
    }
}

void delay(int cnt)
{
    OPTION_REG=0X38;// 0011 1000
    TMR0= 256 - cnt;
    while (TMR0IF==0);
    TMR0IF=0;
}
