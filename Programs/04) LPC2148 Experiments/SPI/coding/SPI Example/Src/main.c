                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             #include <LPC214x.h>


void Init_UART0(void);
int UART0_Tx_Byte(unsigned char data);
void UART0_SendStr(const unsigned char *str);

void delay_1ms(int t);

void init_PLL0(void);

#define LSB_ADDR 0x01
#define MSB_ADDR 0x00



int main()
{
   unsigned int Status;
   unsigned int Data;
 

    init_PLL0();    // set the PCLK to 30Mhz

    PINSEL0 =(0x01<<8)|(0x01<<10)|(0x01<<12); // SCK,MOSI,MISO,SSEL
    PINSEL0 |=0x00000005;     //pin config uart0
    PINSEL1 =0x00000000; 
    PINSEL2 =0x00000000;	  
    
    IO0DIR =(0x01<<8)|(0x01<<9);    // P0.8 goes HIGH
    
    IO0SET = (0x01<<8) ;
    IO0SET = (0x01<<9) ;

    // Set output voltage    
     // Range [0..4095]    
    Data = 0xF000 | 0x800;

    Init_UART0();    
    UART0_SendStr("    SPI EEP EXAMPLE     ");

    delay_1ms(100);
    S0SPCCR = 60; // set sck to 500kHZ
    IO0CLR =(0x01<<8) ;
    S0SPCR =0x78;     // matermode ,  8bits transfer , scK active low, LSB first
    
    delay_1ms(1);
    S0SPDR = Data & 0x00FF;
    while((S0SPSR & 0x80)==0); 
    delay_1ms(1);
    S0SPDR = ((Data & 0xFF00 )>>8);
    S0SPDR = Data;
    while((S0SPSR & 0x80)==0);

    delay_1ms(1);
    IO0SET = (0x01<<8) ;
    IO0CLR =(0x01<<9) ;
    Status = S0SPSR;
    Data = S0SPDR;
   
    UART0_SendStr("\r\n Writing complete\r\n");
   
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


