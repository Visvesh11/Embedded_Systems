#include <LPC214x.h>


void init_PLL0(void);

int main()
{
    
    init_PLL0();    // set the PCLK to 30Mhz

    PINSEL0 =0x00000000; 
    PINSEL1 =(0x01<<10); // set P0.21 to output on match
    PINSEL2 =0x00000000;
    
    IO0DIR =0xffffffff;    // (0x01<<22)
    

    PWMPR = 0x07530;   //set to 1 msec

    PWMPCR = 0;
    PWMPCR = (0x01<<21);// enable PWM5 output
    PWMMCR = (0x01<<1); // reset the PWMTC

    PWMMR0 = 0x06;      // reset at 6 msec
    PWMMR5 = 0x05;     //set at 5 msec
    PWMLER =(0x01<<0)|(0x01<<5); 
    PWMTCR = (0x01<<0)|(0x01<<3);

   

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
