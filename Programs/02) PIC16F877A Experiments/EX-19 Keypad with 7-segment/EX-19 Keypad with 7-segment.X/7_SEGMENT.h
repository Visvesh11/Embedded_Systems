#define _XTAL_FREQ 20000000
#define seven PORTD
unsigned char ca[16] = { 0x08, 0x3E, 0x44, 0x14, 0x32, 0x11, 0x01, 0x3C, 0x00, 0x10 };
unsigned char cc[16] = { 0XF7, 0xC1, 0xBB, 0xEB, 0xCD, 0xEE, 0xFE, 0xC3, 0xFF, 0xEF };

void seven_ca();
void seven_cc();

void seven_ca()
{ 
    unsigned int i;
    TRISD = 0x00;
    for(i=0; i<10; i++)    {        seven = ca[i];        __delay_ms(1000);    }
}

void seven_cc()
{
    unsigned int i;
    TRISD = 0X00;
    for(i=0; i<10; i++)    {        seven = cc[i];        __delay_ms(1000);    }    
}

/* 
 * Comman Anode Connection
 * PORTD0 = B
 * PORTD1 = A
 * PORTD2 = F
 * PORTD3 = G
 * PORTD4 = E
 * PORTD5 = D
 * PORTD6 = C
 * PORTD7 = DP
 */

/* 
 * Comman Cathode Connection
 * PORTD0 = B
 * PORTD1 = A
 * PORTD2 = F
 * PORTD3 = G
 * PORTD4 = E
 * PORTD5 = D
 * PORTD6 = C
 * PORTD7 = DP
 */