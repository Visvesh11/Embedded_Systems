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

#define out1 RD6
#define out2 RD7

void interrupt ISR();

void interrupt ISR()
{
    out1=~out1;
    INTF = 0;
}

int main()
{
    TRISB0 = 1;
    TRISD6 = 0;
    TRISD7 = 0;
    PORTD =0X00;
    INTCON = 0XD0;// 1101 0000
    while(1)
    {
        __delay_ms(1000);
        out2=~out2;
    }
}

