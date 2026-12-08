#define _XTAL_FREQ 20000000

#define rs RD5
#define rw RD6
#define en RD7
#define lcd_data PORTB

void cmd(unsigned char a);
void dat(unsigned char b);
void lcd_init();
void show(char *s);

void cmd(unsigned char a)
{
    lcd_data=a;    rs=0;    rw=0;    en=1;    __delay_ms(100);    en=0;
}

void dat(unsigned char b)
{
    lcd_data=b;    rs=1;    rw=0;    en=1;    __delay_ms(100);    en=0;
}

void lcd_init()
{
    cmd(0x38);
    cmd(0x0e);
    cmd(0x01);
    cmd(0x06);
    cmd(0x0c);
    cmd(0x80);
}

void show(char *s)
{
    while(*s)     {    dat(*s++);    }
}