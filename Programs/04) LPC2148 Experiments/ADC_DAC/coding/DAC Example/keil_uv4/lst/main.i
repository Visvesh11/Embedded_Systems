#line 1 "..\\Src\\main.c"
#line 1 "D:\\working\\software\\keiluv4\\ARM\\Inc\\Philips\\LPC214x.h"
 
 
 
 
 
 
 
 




 
#line 57 "D:\\working\\software\\keiluv4\\ARM\\Inc\\Philips\\LPC214x.h"

 




 
#line 90 "D:\\working\\software\\keiluv4\\ARM\\Inc\\Philips\\LPC214x.h"

 




 





 





 


 



 





 


 


 


 
#line 148 "D:\\working\\software\\keiluv4\\ARM\\Inc\\Philips\\LPC214x.h"

 
#line 167 "D:\\working\\software\\keiluv4\\ARM\\Inc\\Philips\\LPC214x.h"

 
#line 184 "D:\\working\\software\\keiluv4\\ARM\\Inc\\Philips\\LPC214x.h"

 
#line 201 "D:\\working\\software\\keiluv4\\ARM\\Inc\\Philips\\LPC214x.h"

 
#line 218 "D:\\working\\software\\keiluv4\\ARM\\Inc\\Philips\\LPC214x.h"

 
#line 227 "D:\\working\\software\\keiluv4\\ARM\\Inc\\Philips\\LPC214x.h"

 
#line 236 "D:\\working\\software\\keiluv4\\ARM\\Inc\\Philips\\LPC214x.h"

 






 
#line 254 "D:\\working\\software\\keiluv4\\ARM\\Inc\\Philips\\LPC214x.h"

 
#line 282 "D:\\working\\software\\keiluv4\\ARM\\Inc\\Philips\\LPC214x.h"

 
#line 296 "D:\\working\\software\\keiluv4\\ARM\\Inc\\Philips\\LPC214x.h"

 
#line 310 "D:\\working\\software\\keiluv4\\ARM\\Inc\\Philips\\LPC214x.h"

 


 


 





 
#line 363 "D:\\working\\software\\keiluv4\\ARM\\Inc\\Philips\\LPC214x.h"




#line 2 "..\\Src\\main.c"


void init_PLL0(void);

int main()
{
    
    init_PLL0();    

    (*((volatile unsigned long *) 0xE002C000)) =0x00000000; 
    (*((volatile unsigned long *) 0xE002C004)) =(0x02<<18);  
    (*((volatile unsigned long *) 0xE002C014)) =0x00000000;
    
    (*((volatile unsigned long *) 0xE006C000)) = (0x1<<16) ;
    (*((volatile unsigned long *) 0xE006C000)) |= (0x258<<6) ;

    while(1);
}

void init_PLL0(void)
{

    (*((volatile unsigned char *) 0xE01FC084)) = 0x00000024;
    
    (*((volatile unsigned char *) 0xE01FC080)) = 0x00000001;
    
    (*((volatile unsigned char *) 0xE01FC08C)) = 0x000000AA;
    (*((volatile unsigned char *) 0xE01FC08C)) = 0x00000055;

    while( !( (*((volatile unsigned short*) 0xE01FC088)) & 0x00000400 ));

    (*((volatile unsigned char *) 0xE01FC080)) = 0x00000003;

    (*((volatile unsigned char *) 0xE01FC08C)) = 0x000000AA;
    (*((volatile unsigned char *) 0xE01FC08C)) = 0x00000055;

    (*((volatile unsigned char *) 0xE01FC100)) = 0x00000002; 
}
