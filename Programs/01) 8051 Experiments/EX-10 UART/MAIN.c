#include<reg51.h>
#include<LCD.h>

void ser_int();
unsigned char rx();
void tx(unsigned char a);
void show_tx(char *s);
void delay(unsigned int time);

int main()
{
	unsigned char get;
	lcd_init();
	ser_int();
	send_cmd(0x80);
	show_dat("Hello Welcome");
	while(1)
	{
		get=rx();
		
		if(get=='0')
			send_cmd(0xc0);
		if(get=='1')
			send_cmd(0x01);
		if(get=='2')
				send_cmd(0x80);
		
		send_dat(get);

	}
}

void ser_int()
{
    SCON=0x50; //0101 0000
    TMOD=0x20; //0010 0000
    TH1=TL1=0xFD;
    TR1=1;
}

unsigned char rx()
{
    while(RI==0);
    RI=0;
    return SBUF;
}

void tx(unsigned char a)
{
    SBUF=a;
    while(TI==0);
    TI=0;
}

void show_tx(char *s)
	{
		while(*s)
		{
			tx(*s++);
			delay(10);
		}
	}

void delay(unsigned int time)
	{
		int i,j;
		for(i=0;i<time;i++)
		for(j=0;j<100;j++);
	}