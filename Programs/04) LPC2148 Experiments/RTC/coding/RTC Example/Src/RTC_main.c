#include<stdlib.h>
#include<stdio.h>
#include <LPC214x.h>


//************User Settings*********************
#define SS	0	// Set seconds
#define MN	30	// Set Minutes
#define HH	10	// Set Hour
#define DD	30	// Set Date
#define MM	4	// Set Month
#define YY	2011// Set Year
//********End of User Settings****************

void RtcInit(void);
void RtcSetTime(int year,int month,int date,int hours,int mins,int seconds);
void rtc0(void)__irq;

void Init_UART0(void);
int UART0_Tx_Byte(unsigned char data);
void UART0_SendStr(const unsigned char *str);

void delay_1ms(int t);

void init_PLL0(void);

int main (void)
{

    init_PLL0();    // set the PCLK to 30Mhz

    PINSEL0 |=0x00050005;     //pin config uart0 & uart1
    PINSEL1=0x00000000;
    PINSEL2=0x00000000;
    
    IODIR0=0xffffffff;
    IODIR1=0xffffffff;
    
    Init_UART0();    
    UART0_SendStr("\r\n    RTC EXAMPLE     \r\n");

    RtcInit() ;
    while(1);
  
}

 void init_PLL0(void)
{

    PLL0CFG = 0x00000024;
    
    PLL0CON = 0x00000001;
    
    PLL0FEED = 0x000000AA;
    PLL0FEED = 0x00000055;

    while( !( PLL0STAT & 0x00000400 ));

    PLL0CON = 0x00000003;

    PLL0FEED = 0x000000AA;
    PLL0FEED = 0x00000055;

    VPBDIV = 0x00000002; // PCLK is  i.e 30Mhz
}

// 01/02/2015 12:12:12
char timeBuffer[30];
void  RtcInit(void) 
{

   ILR = 3;     // Disable 32'768 interrupt
   // 00010001 
   CCR = 0x11;     // Clock enable + 32'767Hz quartz enable
   CIIR = 0x01;     // Interupt every second
   RtcSetTime(YY,MM,DD,HH,MM,SS);
   
   VICVectAddr10 = (unsigned long)rtc0;     // set interrupt vector in 1
   VICVectCntl10 = 0x0000002D;     // use it for RTC Interrupt
   VICIntEnable = 0x00002000;     // Enable RTC Interrupt
}
           
void RtcSetTime(int year,int month,int date,int hours,int mins,int seconds) 
{
	CCR   = 0x00000002;
	YEAR  = year;
	MONTH = month;
	DOM   = date;
	HOUR  = hours;
	MIN   = mins;
	SEC   = seconds;
	CCR   = 0x00000011;
}																				    


void rtc0(void)__irq
{
  if(ILR&1)
  {
      sprintf(timeBuffer,"\r\n%02d/%02d/%04d  %02d:%02d:%02d",DOM,MONTH,YEAR,HOUR,MIN,SEC);
      UART0_SendStr((const unsigned char*)timeBuffer);
  ILR |= 1;     // Clear interrupt flag
  } 
  VICVectAddr = 0;     // Acknowledge Interrupt

}

void  Init_UART0(void)
{  
   unsigned int Baud16;
   U0LCR = 0x83;
   Baud16 = (30000000 / 16) / 9600;  
   U0DLM = Baud16 / 256;                     
   U0DLL = Baud16 % 256;                  
   U0LCR = 0x03;
}

int  UART0_Tx_Byte(unsigned char data)
{  																																																																																																                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      
   U0THR = data;                
   while((U0LSR&0x40)==0 );
   return 0;
   
}

void  UART0_SendStr(const unsigned char *str)
{  
   while(1)
   {  
      if( *str == '\0' ) break;
      UART0_Tx_Byte(*str++);       
   }
}
/*************** Delay function ******************/

void delay_1ms(int t)
{
unsigned int i;
while((t--)>0)
{
for(i=0;i<7500;i++);                                   								                                                                                                                                                                                                                                                                                                                                                                                                         
 }
}

