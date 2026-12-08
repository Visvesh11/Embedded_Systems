
#include <LPC214x.h>


#define EEP_READ_ADDR 0xA1
#define EEP_WRITE_ADDR 0xA0

#define LSB_ADDR 0x01
#define MSB_ADDR 0x00

#define  I2C_FLAG_AA    (1<<2)
#define  I2C_FLAG_SI    (1<<3)
#define  I2C_FLAG_STA   (1<<5)
#define  I2C_FLAG_I2EN  (1<<6)
#define  I2C_FLAG_STO   (1<<4)

void Init_UART0(void);
int UART0_Tx_Byte(unsigned char data);
void UART0_SendStr(const unsigned char *str);

void delay_1ms(int t);


/*
 *
 * i2c freq = pclk/ (I2C0SCLH + I2C0SCLL)
 * 400KHZ = 30 MHZ / (I2C0SCLH + I2C0SCLL)
 *       I2C0SCLH = 0x25
 *       I2C0SCLL = 0x25
 */
void init_PLL0(void);
void I2C_ISR(void) __irq;
void I2C_Stop(void);
void I2C_Start(void);

unsigned char readFlag;
unsigned char rr;
unsigned char i2cCondition;
char eep_data;



int main()
{
    
    init_PLL0();    // set the PCLK to 30Mhz


    PINSEL0 =0x00000000; //
    PINSEL0 |= (0x01<<4)|(0x01<<6); // set I2C0 pins for operation.
    PINSEL0 |=0x00000005;     //pin config uart0
    PINSEL1 =0x00000000;
    PINSEL2 =0x00000000;
    
    Init_UART0();    
    UART0_SendStr("    I2C EEP EXAMPLE     ");

   
   delay_1ms(200); 
   VICVectCntl10 	=	(0x20|9);
   VICVectAddr10   =   (unsigned long)I2C_ISR;
   VICIntSelect 	&=	(~(0x01<<9));
   VICIntEnable|=	(0x01<<9);

   delay_1ms(100); 
   I2C0CONCLR = 0x6c;
   delay_1ms(100); 

   I2C0CONSET |= I2C_FLAG_I2EN ; // I2C enable
     
     // set 400Khz I2C clock
    delay_1ms(100); 
    I2C0SCLH = 0x25;
    I2C0SCLL = 0x25;
    delay_1ms(100); 
  


    delay_1ms(100);
    UART0_SendStr("\r\n Writing A to eeprom\r\n");
   // write data to EEPROM
    rr =0;
    readFlag =0;
    eep_data = 'Q';
    delay_1ms(100);
    I2C_Start(); 

    delay_1ms(1000);
   
    UART0_SendStr("\r\n Reading from eeprom\r\n");
    // read data from EEPROM
   rr =1;
   readFlag =0;
   eep_data =0;
   delay_1ms(100); 
   I2C_Start();

  
   
   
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

void I2C_Start()
{
    
   
   I2C0CONSET = I2C_FLAG_STA ; // set start bit

}
void I2C_Stop()
{
  I2C0CONSET  = 0x10; // stop condition

}

void I2C_Write_Byte(unsigned char dat)
{
    I2C0DAT = dat   ;
}


void I2C_ISR(void) __irq
{
     //UART0_Tx_Byte(I2C0STAT);
     switch(I2C0STAT)
     {

        case 0x08:  // start bit sent
                    UART0_SendStr("\r\nSTART\r\n");
                    if(readFlag)
                    {
                        I2C0DAT = EEP_READ_ADDR   ;
                    }
                    else
                    {
                        I2C0DAT = EEP_WRITE_ADDR  ;
                    }
                    I2C0CONCLR = (I2C_FLAG_STA|I2C_FLAG_SI); //  clear start bit
                                                              //clear i2c interrupt flag
                    i2cCondition =0x01;
                    
                    break;
        case 0x10:    // salve address + write,ACK,
                        // write data to tx register
                    UART0_SendStr("\r\nREPEAT START\r\n");
                    if(readFlag)
                    {
                        I2C0DAT = EEP_READ_ADDR   ;
                    }
                    else
                    {
                        I2C0DAT = EEP_WRITE_ADDR  ;
                    }
                   i2cCondition =0x01;
                   I2C0CONCLR = (I2C_FLAG_STA|I2C_FLAG_SI); 
                   break;
        // write status --->>
        case 0x18:    // salve address + write,ACK,
                        // write data to tx register
                   UART0_SendStr("\r\nSLA+W ACK\r\n");
                    
                   if(i2cCondition == 0x01)
                   {
                        I2C0DAT = MSB_ADDR;
                        i2cCondition =0x02;
                        UART0_SendStr("\r\nMSB ADDR SENT\r\n");
                   }
                   I2C0CONCLR = (I2C_FLAG_STA|I2C_FLAG_SI);
                   break;
        case 0x20:      // salve address + write,not ACK,
                        // write address again to tx register
                    UART0_SendStr("\r\nSLA+W NACK\r\n");
                   
                   I2C0CONCLR = (I2C_FLAG_SI);
   
                    break; 
        case 0x28:                  // data sent , ACK 
                   UART0_SendStr("\r\nDAT TX, ACK\r\n");   
                   if(i2cCondition == 0x02)
                   {
                       I2C0DAT = LSB_ADDR;
                       i2cCondition =0x03;
                       UART0_SendStr("\r\nLSB ADDR SENT\r\n");
                        I2C0CONCLR = (I2C_FLAG_STA|I2C_FLAG_SI); 
                   }
                   else if(i2cCondition == 0x03)
                   {
                    
                           I2C0DAT = eep_data;
                           i2cCondition =0x04;
                           UART0_SendStr("\r\nDATA SENT\r\n");
                           I2C0CONCLR = (I2C_FLAG_STA|I2C_FLAG_SI); 
                            
                     
                   }
                   else if(i2cCondition == 0x04)
                   {
                       if(rr)
                       {
                          readFlag =1;
 
                            I2C_Start();
                            UART0_SendStr("\r\nREPEAT START SENT\r\n");
                           
                            I2C0CONCLR = (I2C_FLAG_SI);
                       }
                       else
                       {    I2C0CONCLR = (I2C_FLAG_SI);
                            I2C0CONSET = I2C_FLAG_STO ; // stop condition
                            UART0_SendStr("\r\nSTOP SENT\r\n");
                            
                       }
                       
                   }
                   else if(i2cCondition == 0x05)
                   {
                        eep_data =I2C0DAT;
                      UART0_Tx_Byte(0x20);
                      UART0_Tx_Byte(eep_data);
                      I2C0CONCLR  = (I2C_FLAG_STA|I2C_FLAG_SI); // stop condition
                      I2C0CONSET = I2C_FLAG_STO;
                   }
                    
                    
                  
                    break;
         case 0x30:                  // data sent , NACK 
                   UART0_SendStr("\r\nDAT TX, NACK\r\n"); 
                   if(i2cCondition == 0x02)
                   {
                       I2C0DAT = LSB_ADDR;
                       i2cCondition =0x03;
                       UART0_Tx_Byte('M');
                   }
                   else if(i2cCondition == 0x03)
                   {
                       
                       if(rr)
                       {
                            readFlag =1;
                            I2C0CONSET = I2C_FLAG_STO;
                            
                            I2C_Start();

                            UART0_Tx_Byte('R');
                       }
                       else
                       {
                           I2C0DAT = eep_data;
                           i2cCondition =0x04;
                           UART0_Tx_Byte('D');
                            
                       }
                   }
                   else if(i2cCondition == 0x04)
                   {
                       if(rr)
                       {
                          readFlag =1;
 
                            I2C_Start();
                     
                            UART0_Tx_Byte('R');
                       }
                       else
                       {
                            I2C0CONSET |= I2C_FLAG_STO ; // stop condition
                            UART0_Tx_Byte('Z');
                            
                       }
                       
                   }
                   else if(i2cCondition == 0x05)
                   {
                        eep_data =I2C0DAT;
                     
                      UART0_Tx_Byte(0x20);
                      UART0_Tx_Byte(eep_data);
                      I2C0CONCLR  |= (I2C_FLAG_STA|I2C_FLAG_SI); // stop condition
                      I2C0CONSET |= I2C_FLAG_STO;
                   }
                    
                    break;
        // write status <<---              

        // read status --->>
        case 0x40:    // salve address + write,ACK,
                        // write data to tx register
                   //I2C0DAT = LSB_ADDR;
                   UART0_SendStr("\r\nSLA + R, ACK\r\n");
                   i2cCondition =0x02;
                   I2C0CONCLR = (I2C_FLAG_SI);
                   break;
        case 0x48:    // salve address + write,NACK,
                        // write data to tx register
                   UART0_SendStr("\r\nSLA + R, NACK\r\n");
                   I2C0CONCLR = (I2C_FLAG_SI);
                   break;
        case 0x50:                  // data sent , ACK 
                    UART0_SendStr("\r\nDAT RX, ACK\r\n");
                   if(i2cCondition == 0x02)
                   {
                      eep_data =I2C0DAT;
                      i2cCondition =0x03;
                      UART0_Tx_Byte(0x20);
                      UART0_Tx_Byte(eep_data);
                      I2C0CONCLR  = (I2C_FLAG_STA|I2C_FLAG_SI); // stop condition
                      I2C0CONSET = I2C_FLAG_STO;
                   }
                     I2C0CONCLR = (I2C_FLAG_SI);
                    break;
        case 0x58:    // salve address + write,NACK,
                        // write data to tx register
                   UART0_SendStr("\r\nDAT RX, NACK\r\n");
                   if(i2cCondition == 0x02)
                   {
                      eep_data =I2C0DAT;
                      i2cCondition =0x03;
                      UART0_SendStr("\r\nDATA READ=");
                      UART0_Tx_Byte(eep_data);
                      UART0_SendStr("\r\n");
                      I2C0CONCLR  = (I2C_FLAG_STA|I2C_FLAG_SI); // stop condition
                      I2C0CONSET = I2C_FLAG_STO;
                   }
                   I2C0CONCLR = (I2C_FLAG_SI);
                   break;
        // read status <<---
        
     }

     
     VICVectAddr = 0; 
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



