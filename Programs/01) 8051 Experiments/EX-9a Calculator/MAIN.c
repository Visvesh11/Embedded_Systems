#include<reg51.h>

sbit R1=P1^0;
sbit R2=P1^1;
sbit R3=P1^2;
sbit R4=P1^3;
sbit C1=P1^4;
sbit C2=P1^5;
sbit C3=P1^6;
sbit C4=P1^7;

void keypad();

int main()
	{
	lcd_data=0x00;
	lcd_init();
	
	while(1)
		{
			cmd(0x80);
			show("Enter the button"
			cmd(0xc0);
			keypad();
		}
	}

void keypad()
	{		
		C1=C2=C3=C4=1;
		R2=R3=R4=1;
		R1=0;
		if(C1==R1)
		{
			send_dat('7');
			while(C1==R1);
		}
		else if(C2==R1)
		{
			send_dat('8');
			while(C2==R1);
		}
		else if(C3==R1)
		{
			send_dat('9');
			while(C3==R1);
		}
		else if(C4==R1)
		{
			send_dat('/');
			while(C4==R1);
		}
	}