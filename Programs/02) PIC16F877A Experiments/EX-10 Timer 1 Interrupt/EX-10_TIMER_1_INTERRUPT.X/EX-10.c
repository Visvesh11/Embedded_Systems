#pragma config FOSC = HS        // Oscillator Selection bits (HS oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = OFF        // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3 is digital I/O, HV on MCLR must be used for programming)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)

#include <xc.h>

#define _XTAL_FREQ 20000000

#define LED PORTB

void interrupt ISR()
{
    LED = ~LED;
    TMR1H             =0XFF;
    TMR1L              =0XFB;
    TMR1IF = 0;
}

int main()
{
    TRISB               = 0X00;
    TRISA               = 1;
    LED                  =0X00;
    INTCON           =  0XC0;// 1100 0000
    PIE1                 = 0X01;
    PIR1                 = 0X00;
    OPTION_REG   = 0X00;
    T1CON              = 0X0B;// 0000 1011
    TMR1H             =0XFF;
    TMR1L              =0XFB;
    while(1);
}

