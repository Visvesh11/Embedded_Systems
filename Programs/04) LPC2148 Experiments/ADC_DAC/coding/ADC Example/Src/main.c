#include <LPC214x.h>
#include <stdio.h>

#define SW4 20	 //port 0.20

void Init_UART0(void);
int UART0_Tx_Byte(unsigned char data);
void UART0_SendStr(const unsigned char *str);

void delay_1ms(int t);

void init_PLL0(void);

void adcFnc(void);
void init_adc0(void);
int read_adc0_data(void);

void adcFnc()
{
  char txString[30];

    
      sprintf(txString,"\r\nADC Value = %d",read_adc0_data()) ;
      UART0_SendStr((unsigned char*)txString);
      

}
int main()
{
    
    init_PLL0();    // set the PCLK to 30Mhz

    PINSEL0 |=0x00050005;     //pin config uart0 & uart1
    PINSEL1=0x00000000;
    PINSEL2=0x00000000;
    
    IODIR0=0xffffffff;
    IODIR0 &=(unsigned long)(~(0x01<<SW4));
    
    Init_UART0();

    UART0_SendStr("\r\nADC BURST MODE EXAMPLE\r\n");
    
    init_adc0();

    while(1)
    {
        UART0_SendStr("\r\nPress Switch for adc");
        while(IOPIN0 ==(IOPIN0|(unsigned long)(1<<SW4)));
        delay_1ms(100);
        adcFnc();
        delay_1ms(1000);        
    }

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


/**** Intialize adc*****/
void init_adc0(void)
{
PINSEL1 &=(unsigned long)(~(0x03<<28));   //clearing 24th and 2th bit 
PINSEL1 |=(0x01<<28);  // for selecting adc0.3 channel

AD0CR = 0; // the adc0 control register
AD0CR |= (0x01<<3);   // select ADC0.3 channel
AD0CR |= (0x0E<< 8);   // select CLKDIV to generate 2Mhz ADC Clk
//AD0CR |= (0x1<< 16);   // select BURST MODE
AD0CR |= (0x1<< 21);   //PDN A/D is operational 
}

int read_adc0_data(void)
{
unsigned int regVal;

AD0CR|=(1<<24);	
delay_1ms(10);
while((AD0GDR&0x80000000)==0);

regVal=(AD0GDR>>6)& 0x03FF;   
delay_1ms(200);
return regVal;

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
