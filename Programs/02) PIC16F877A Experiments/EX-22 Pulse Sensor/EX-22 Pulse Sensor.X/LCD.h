#define _XTAL_FREQ 20000000
#define rs RD5
#define rw RD6
#define en RD7
#define lcd_data PORTB

void lcd_init();
void cmd(unsigned char a);
void dat(unsigned char b);
void show(unsigned char *s);

void lcd_init()
{
    TRISD=0x00;    TRISB=0X00;    lcd_data=0x00;
    cmd(0x38);    cmd(0x0e);    cmd(0x01);    cmd(0x06);    cmd(0x0c);    cmd(0x80);
}

void cmd(unsigned char a)
{
    lcd_data=a;    rs=0;    rw=0;    en=1;    __delay_ms(1);    en=0;
}

void dat(unsigned char b)
{
    lcd_data=b;    rs=1;    rw=0;    en=1;    __delay_ms(1);    en=0;
}

void show(unsigned char *s)
{
    while(*s)       { dat(*s++); }
}