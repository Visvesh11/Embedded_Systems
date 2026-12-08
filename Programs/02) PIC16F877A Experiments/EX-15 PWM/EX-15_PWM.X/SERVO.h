#define _XTAL_FREQ 20000000
char dutycycle;

void PWM_INIT();
void PWM_INC();
void PWM_DEC();
void TIM2();

int main()
{
    TRISC2=0;
    PWM_INIT();
    while(1)
    {
        PWM_INC();   
        PWM_DEC();
    }
}

void PWM_INIT()
{
    CCP1CON = 0X0F;
}

void TIM2()
{
    PR2     = 40;
    TMR2    = 0X00;
    T2CON   = 0X7F;
    while(TMR2IF==0);
    TMR2IF=0;
    TMR2ON=0;    
}

void PWM_INC()
{
    for(dutycycle = 0; dutycycle <= PR2; dutycycle++ )
    {
        CCPR1L = dutycycle;
        TIM2();
         __delay_ms(1000);        
    }
}

void PWM_DEC()
{
   for(dutycycle = PR2; dutycycle > 0; dutycycle-- )
   {
       CCPR1L = dutycycle;
       TIM2();
       __delay_ms(1000); 
    }
}