#define _XTAL_FREQ 20000000
char dutycycle;

void PWM_INIT();
void PWM_INC();
void PWM_DEC();

void PWM_INIT()
{
    CCP1CON = 0X0F;  //00 00 11 11
    PR2     = 200;
    TMR2    = 0;
    T2CON   = 0X07;  // 00 00 01 11
}

void PWM_INC()
{
    for(dutycycle = 0; dutycycle <= PR2; dutycycle+=10)
    {
        CCPR1L = dutycycle;
        __delay_ms(500);
    }
}

void PWM_DEC()
{
   for(dutycycle = PR2; dutycycle > 0; dutycycle-=10 )
    {
       CCPR1L = dutycycle;
       __delay_ms(500);
    }
}