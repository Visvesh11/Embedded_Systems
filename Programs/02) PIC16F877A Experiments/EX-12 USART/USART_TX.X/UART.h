#define _XTAL_FREQ 20000000
void USART_ASYNC_TX_RX();
void TX(char a);
void TX_STRING(char *S);
unsigned char RX();

void USART_ASYNC_TX_RX()
{
    TXSTA = 0X26; //0010 0110
    RCSTA = 0X90; //1001 0000
    SPBRG = 129;
}

void TX(char a)
{
    TXREG = a;
    while(TRMT == 0);
}

unsigned char RX()
{
    while(RCIF == 0);
    RCIF = 0;
    return RCREG;
}

void TX_STRING(char *S)
{
    while(*S)
    {
        TX(*S++);
        __delay_ms(1000);
    }
}