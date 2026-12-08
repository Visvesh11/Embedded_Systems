#include <LPC214x.h>


void init_PLL0(void);

int main()
{
    
    init_PLL0();    // set the PCLK to 30Mhz

    PINSEL0 =0x00000000; 
    PINSEL1 =(0x02<<18);  // set as DAC AOUT
    PINSEL2 =0x00000000;
    
    DACR = (0x1<<16) ;
    DACR |= (0x258<<6) ;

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
