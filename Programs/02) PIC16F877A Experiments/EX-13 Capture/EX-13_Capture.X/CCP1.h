#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#include <xc.h>

void compare();
void compare_set();
void compare_reset();

void compare_set()
{
    CCP1CON = 0x08;// 0000 1000
    CCPR1 = 1000;
    compare();
}

void compare_reset()
{
    CCP1CON = 0x09;// 0000 1001
    CCPR1 = 6000;
    compare();
}

void compare()
{
    TMR1  = 0;
    T1CON = 0X31;
    while(CCP1IF == 0);
    CCP1IF = 0;
    while(TMR1IF == 0);
    TMR1IF=0;
    TMR1ON=0;
}
