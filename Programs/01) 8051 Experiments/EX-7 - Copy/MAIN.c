#include<reg51.h>
#define led P0

sbit R1=P1^0;
sbit R2=P1^1;
sbit R3=P1^2;
sbit R4=P1^3;
sbit C1=P1^4;
sbit C2=P1^5;
sbit C3=P1^6;
sbit C4=P1^7;

void row1();
void row2();
void row3();
void row4();

unsigned int seg[11] = {0x40, 0x79, 0x24, 0x30, 0x19, 0x12, 0x02, 0x78, 0x00, 0x10, 0XFF};

int main ()
	{
		while(1)
   	 {
			 row1();
			 row2();
			 row3();
			 row4();
		 }
	}
		
void row1()
{
	R1=0;
	R2=R3=R4=1;
	
	if(C1==R1)
	{
		led=seg[1];
		while(C1==R1);
	}
	else if(C2==R1)
	{
		led=seg[2];
		while(C2==R1);
	}
	else if(C3==R1)
	{
		led=seg[3];
		while(C3==R1);
	}
	else if(C4==R1)
	{
		led=seg[10];
		while(C4==R1);
	}
}

void row2()
{
	R2=0;
	R1=R3=R4=1;
	
	if(C1==R2)
	{
		led=seg[4];
		while(C1==R2);
	}
	else if(C2==R2)
	{
		led=seg[5];
		while(C2==R2);
	}
	else if(C3==R2)
	{
		led=seg[6];
		while(C3==R2);
	}
	else if(C4==R2)
	{
		led=seg[10];
		while(C4==R2);
	}
}

void row3()
{
	R3=0;
	R2=R1=R4=1;
	
	if(C1==R3)
	{
		led=seg[7];
		while(C1==R3);
	}
	else if(C2==R3)
	{
		led=seg[8];
		while(C2==R3);
	}
	else if(C3==R3)
	{
		led=seg[9];
		while(C3==R3);
	}
	else if(C4==R3)
	{
		led=seg[10];
		while(C4==R3);
	}
}

void row4()
{
	R4=0;
	R2=R3=R4=1;
	
	if(C1==R4)
	{
		led=seg[10];
		while(C1==R4);
	}
	else if(C2==R4)
	{
		led=seg[0];
		while(C2==R4);
	}
	else if(C3==R4)
	{
		led=seg[10];
		while(C3==R4);
	}
	else if(C4==R4)
	{
		led=seg[10];
		while(C4==R4);
	}
}