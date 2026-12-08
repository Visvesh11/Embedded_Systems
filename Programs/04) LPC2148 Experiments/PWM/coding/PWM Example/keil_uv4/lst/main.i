#line 1 "..\\Src\\main.c"
#line 1 "C:\\Keil_v5\\ARM\\INC\\Philips\\LPC214x.h"
 
 
 
 
 
 
 
 




 
#line 57 "C:\\Keil_v5\\ARM\\INC\\Philips\\LPC214x.h"

 




 
#line 90 "C:\\Keil_v5\\ARM\\INC\\Philips\\LPC214x.h"

 




 





 





 


 



 





 


 


 


 
#line 148 "C:\\Keil_v5\\ARM\\INC\\Philips\\LPC214x.h"

 
#line 167 "C:\\Keil_v5\\ARM\\INC\\Philips\\LPC214x.h"

 
#line 184 "C:\\Keil_v5\\ARM\\INC\\Philips\\LPC214x.h"

 
#line 201 "C:\\Keil_v5\\ARM\\INC\\Philips\\LPC214x.h"

 
#line 218 "C:\\Keil_v5\\ARM\\INC\\Philips\\LPC214x.h"

 
#line 227 "C:\\Keil_v5\\ARM\\INC\\Philips\\LPC214x.h"

 
#line 236 "C:\\Keil_v5\\ARM\\INC\\Philips\\LPC214x.h"

 






 
#line 254 "C:\\Keil_v5\\ARM\\INC\\Philips\\LPC214x.h"

 
#line 282 "C:\\Keil_v5\\ARM\\INC\\Philips\\LPC214x.h"

 
#line 296 "C:\\Keil_v5\\ARM\\INC\\Philips\\LPC214x.h"

 
#line 310 "C:\\Keil_v5\\ARM\\INC\\Philips\\LPC214x.h"

 


 


 





 
#line 363 "C:\\Keil_v5\\ARM\\INC\\Philips\\LPC214x.h"

#line 2 "..\\Src\\main.c"


void init_PLL0(void);

int main()
{
    
    init_PLL0();    

    (*((volatile unsigned long *) 0xE002C000)) =0x00000000; 
    (*((volatile unsigned long *) 0xE002C004)) =(0x01<<10); 
    (*((volatile unsigned long *) 0xE002C014)) =0x00000000;
    
    (*((volatile unsigned long *) 0xE0028008)) =0xffffffff;    
    

    (*((volatile unsigned long *) 0xE001400C)) = 0x07530;   

    (*((volatile unsigned long *) 0xE001404C)) = 0;
    (*((volatile unsigned long *) 0xE001404C)) = (0x01<<21);
    (*((volatile unsigned long *) 0xE0014014)) = (0x01<<1); 

    (*((volatile unsigned long *) 0xE0014018)) = 0x06;      
    (*((volatile unsigned long *) 0xE0014044)) = 0x05;     
    (*((volatile unsigned long *) 0xE0014050)) =(0x01<<0)|(0x01<<5); 
    (*((volatile unsigned long *) 0xE0014004)) = (0x01<<0)|(0x01<<3);

   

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
