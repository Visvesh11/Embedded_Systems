#include"LCD.h"

#define _XTAL_FREQ 20000000
#define rs RC5
#define rw RC6
#define en RC7
#define lcd_data PORTD

void lcd_init()
{
    TRISC5=0;
    TRISC6=0;
    TRISC7=0;
    TRISD=0X00;
    
    cmd(0x38);
    cmd(0x0e);
    cmd(0x01);
    cmd(0x06);
    cmd(0x0c);
    cmd(0x80);
}

void cmd(unsigned char a)
{
    lcd_data=a;
    rs=0;
    rw=0;
    en=1;
    __delay_ms(1);
    en=0;
}

void dat(unsigned char b)
{
    lcd_data=b;
    rs=1;
    rw=0;
    en=1;
    __delay_ms(1);
    en=0;
}

void show(unsigned char *s)
{
    while(*s) {
        dat(*s++);
    }
}