#define _XTAL_FREQ 20000000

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
