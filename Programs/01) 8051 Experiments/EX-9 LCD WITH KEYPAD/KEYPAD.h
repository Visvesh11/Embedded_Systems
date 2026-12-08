sbit R1=P1^0;
sbit R2=P1^1;
sbit R3=P1^2;
sbit R4=P1^3;
sbit C1=P1^4;
sbit C2=P1^5;
sbit C3=P1^6;
sbit C4=P1^7;

void keypad();
void row1();
void row2();
void row3();
void row4();
	
void keypad()
	{
		row1();
		row2();
		row3();
		row4();
	}

void row1()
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

void row2()
	{
	  C1=C2=C3=C4=1;
		R1=R3=R4=1;
		R2=0;
		if(C1==R2)
		{
			send_dat('4'); // led = 0xFF
			while(C1==R2);
		}
		else if(C2==R2)
		{
			send_dat('5');
			while(C2==R2);
		}
		else if(C3==R2)
		{
			send_dat('6');
			while(C3==R2);
		}
		else if(C4==R2)
		{
			send_dat('*');
			while(C4==R2);
		}
	}
	
void row3()
	{
	  C1=C2=C3=C4=1;
		R2=R1=R4=1;
		R3=0;
		if(C1==R3)
		{
			send_dat('1'); // led = 0xFF
			while(C1==R3);
		}
		else if(C2==R3)
		{
			send_dat('2');
			while(C2==R3);
		}
		else if(C3==R3)
		{
			send_dat('3');
			while(C3==R3);
		}
		else if(C4==R3)
		{
			send_dat('-');
			while(C4==R3);
		}
	}
	
void row4()
	{
	  C1=C2=C3=C4=1;
		R2=R3=R1=1;
		R4=0;
		if(C1==R4)
		{
			send_cmd(0x01); // led = 0xFF
			send_cmd(0x80);
	    show_dat("Enter the Number");
			while(C1==R4);
		}
		else if(C2==R4)
		{
			send_dat('0');
			while(C2==R4);
		}
		else if(C3==R4)
		{
			send_dat('=');
			while(C3==R4);
		}
		else if(C4==R4)
		{
			send_dat('+');
			while(C4==R4);
		}
	}