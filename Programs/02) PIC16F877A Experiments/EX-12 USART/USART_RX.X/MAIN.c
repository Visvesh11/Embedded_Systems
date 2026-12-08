
// PIC16F877A Configuration Bit Settings

// 'C' source line config statements

// CONFIG
#pragma config FOSC = HS        // Oscillator Selection bits (HS oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = OFF         // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3/PGM pin has PGM function; low-voltage programming enabled)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include <xc.h>
#include "UART.h"
#include"LCD.h"
#define _XTAL_FREQ 20000000

int main()
{
    char GET;
    int i;
    TRISD=0X00;
    TRISB=0X00;
    TRISC6 = 0;
    TRISC7 = 1;
    USART_ASYNC_TX_RX();
    lcd_init();

    while(1)
    {
        cmd(0x80);
        show("Recieved value");
        cmd(0xc0);
        for(i=0;i<7;i++)
        {
            GET = RX();
            dat(GET);
         }
        cmd(0x01);
    }
}
