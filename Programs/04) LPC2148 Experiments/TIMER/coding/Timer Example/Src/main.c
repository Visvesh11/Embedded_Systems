#include <LPC214x.h>


void init_PLL0(void);

int main()
{
    
    init_PLL0();    // set the PCLK to 30Mhz

    PINSEL0 =0x00000000; // set P0.22 to output on match
    PINSEL1 =(0x03<<12);
    PINSEL2 =0x00000000;
    
    IO0DIR =0xffffffff;    // (0x01<<22)
    

    T0PR = 0x07530;   //set to 1 msec
    T0TCR =0x20; // clear the timer 
    T0CTCR =0;   // timer mode

    T0MCR = 3; // enbale match 0 interrupt and TC reset
    T0MR0 = 10; // 10 millisec
    T0EMR = (0x03<<4); // toggle the p0.5 on match
    
    T0TCR =0x01; // start the timer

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
