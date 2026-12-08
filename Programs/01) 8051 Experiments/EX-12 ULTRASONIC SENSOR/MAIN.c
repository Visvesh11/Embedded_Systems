#include<reg51.h>

sfr16 DPTR=0x82;
sbit trig=P3^5;
sbit echo=P3^2;
unsigned int range=0;

void ser_int();
void tx(unsigned char a);
void show_tx(unsigned char *s);
void send_pulse();
void delay();

void ser_int()
{
    SCON=0x50;
    TMOD=0x29;
    TH0=TL0=0;
    TR0=1;
    TH1=0xFD;
    TR1=1;
}

void tx(unsigned char a)
{
    SBUF=a;
    while(TI==0);
    TI=0;
}

void show_tx(unsigned char *s)
	{
		while(*s)
		{
			tx(*s++);
		}
	}

void send_pulse() 
{
	int i;
  TH0=0x00;TL0=0x00; 
  trig=1;
	for(i=0;i<9;i++);
  trig=0;
}

void delay()
{
	int i,j;
	for(i=0;i<1000;i++)
	for(j=0;j<100;j++);
}

unsigned char ultrasonic()
{
  unsigned char get;
  send_pulse();
  while(!echo);
  while(echo);
  DPTR=(TH0<<8)|TL0;
  TH0=TL0=0xff;
  if(DPTR<38000)
    get=DPTR/59;
  else
    get=0;
  return get;
}

void main()
{
  ser_int();
  show_tx("DISTANCE ");
  P3|=(1<<2);
  while(1) {
    range=ultrasonic();
    tx((range/100)+48);
    tx(((range%100)/10)+48);
    tx(((range%100)/10)+48);
		show_tx("cm");
		delay();
  }
}