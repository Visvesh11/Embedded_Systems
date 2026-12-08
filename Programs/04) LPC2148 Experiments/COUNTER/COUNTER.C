#include<LPC214X.H>

void delay()
{
int i;
for(i=0;i<=0XFFFF;i++);
}

void lcd_data(unsigned int A)
{
IOPIN1=(A<<16);
IOSET1=(1<<24);
IOSET1=(1<<25);
delay();
IOCLR1=(1<<25);
}

void lcd_command(unsigned char B)
{
IOPIN1=(B<<16);
IOCLR1=(1<<24);
IOSET1=(1<<25);
delay();
IOCLR1=(1<<25);
}

void LCD_INTILI()
{
lcd_command(0x38);
lcd_command(0x0C);
lcd_command(0x01);
lcd_command(0x06);
lcd_command(0x80);
}

void con_pll()
{
PLL0CFG=0X24;
PLL0CON=0X01;
PLL0FEED=0XAA;
PLL0FEED=0X55;
while((PLL0STAT&(1<<10))== 0);
PLL0CON=0X03;
PLL0FEED=0XAA;
PLL0FEED=0X55;
VPBDIV=0X01;
}

void counter()
{
T0CTCR=0X2;
T0CCR=0X1;
T0PC=0;
T0TCR=0X2;
T0TCR=0X1;	
}

void print(unsigned char *p)
{
while(*p)
{
lcd_data(*p++);
}
}


int main()
{
int i;
PINSEL0=0X20;
IODIR1=(0XFFF<<16);
con_pll();
LCD_INTILI();
counter();
print("COUNT VALUE");
while(1)
{
	
i=T0TC;
lcd_command(0xC0);
lcd_data((i/1000000000)+48);
lcd_data(((i/100000000)%10)+48);
lcd_data(((i/10000000)%10)+48);
lcd_data(((i/1000000)%10)+48);
lcd_data(((i/100000)%10)+48);
lcd_data(((i/10000)%10)+48);
lcd_data(((i/1000)%10)+48);
lcd_data(((i/100)%10)+48);
lcd_data(((i/10)%10)+48);
lcd_data((i%10)+48);	
}
}

