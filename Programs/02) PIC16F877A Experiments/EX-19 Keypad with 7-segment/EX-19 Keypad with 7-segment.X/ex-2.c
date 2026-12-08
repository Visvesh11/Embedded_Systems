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
#define seven PORTD
#define r1 RB0
#define r2 RB1
#define r3 RB2
#define r4 RB3
#define c1 RB4
#define c2 RB5
#define c3 RB6
#define c4 RB7

void keypad();

int main()
{
    TRISD = 0x00;
    TRISB = 0xf0;
    while(1)
    {
        keypad();
    }
}

void keypad()
{
    c1=c2=c3=c4=1;
    r2=r3=r4=1;
    r1=0;

    if (c1==r1)
    {
        while(c1==r1);
        seven = 0xfd;
    }
    else if (c2==r1)
    {
        while(c2==r1);
        seven = 0xff;
    }
    else if (c3==r1)
    {
        while(c3==r1);
        seven = 0xf0;
    }
    else if (c4==r1)
    {
        while(c4==r1);
        seven = 0xe6;
    }

    c1=c2=c3=c4=1;
    r1=r3=r4=1;
    r2=0;

    if (c1==r2)
    {
        while(c1==r2);
        seven = 0xfd;
    }
    else if (c2==r2)
    {
        while(c2==r2);
        seven = 0xff;
    }
    else if (c3==r2)
    {
        while(c3==r2);
        seven = 0xf0;
    }
    else if (c4==r2)
    {
        while(c4==r2);
        seven = 0xe6;
    }

}
