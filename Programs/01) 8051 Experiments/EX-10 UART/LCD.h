#define lcd_data P1
sbit RS=P0^0;
sbit RW=P0^2;
sbit EN=P0^1;

void lcd_init();
void send_cmd(unsigned char a);
void send_dat(unsigned char b);
void show_dat(unsigned char *s);
void lcd_delay(unsigned int time);

void send_cmd(unsigned char a)
	{
		lcd_data=a;
		RS=0;
		RW=0;
		EN=1;
		lcd_delay(10);
		EN=0;
	}

void lcd_init()
	{
		send_cmd(0x38);
		send_cmd(0x0e);
		send_cmd(0x01);
		send_cmd(0x06);
		send_cmd(0x80);
		send_cmd(0x0c);
	}

void send_dat(unsigned char b)
	{
		lcd_data=b;
		RS=1;
		RW=0;
		EN=1;
		lcd_delay(10);
		EN=0;
	}

void show_dat(unsigned char *s)
	{
		while(*s)
			{
				send_dat(*s++);
			}
	}

void lcd_delay(unsigned int time)
	{
		int i,j;
		for(i=0;i<time;i++)
		for(j=0;j<100;j++);
	}