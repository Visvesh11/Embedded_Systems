#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#include <xc.h>
#include "UART.h"
#include"LCD.h"
#define _XTAL_FREQ 20000000

int main()
{
    TRISC6 = 0;
    TRISC7 = 1;
    USART_ASYNC_TX_RX();
    
    TX(0x7E);
    TX(0xFF);
    TX(0x06);
    TX(0x0D);
    TX(0x00);
    TX(0x00);
    TX(0x00);
    TX(0x00);
    TX(0xFE);
    
    while(1)
    {
    }
}
