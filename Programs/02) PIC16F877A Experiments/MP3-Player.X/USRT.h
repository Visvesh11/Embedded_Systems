void USART_SYNC_MASTER_TX();
void USART_SYNC_SLAVE_RX();
void MTX(char a);
unsigned  char void MRX();
void STX(char a);
unsigned  char void SRX();

void USART_SYNC_MASTER_TX()
{
    TXSTA = 0XB2;   //MASTER = 0B 1011 0010
    RCSTA = 0X80;   //MASTER = 0B 1000 0000
    SPBRG = 1;
}
void USART_SYNC_SLAVE_RX()
{
    TXSTA = 0X12;   //MASTER = 0B 0001 0010
    RCSTA = 0X90;   //MASTER = 0B 1001 0000
}

void MTX(char a)
{
    TXREG = a;
    while((TRMT == 0) || (TXIF == 0));
    TXIF = 1;
}
unsigned  char void MRX()
{
    while(RCIF == 0);
    RCIF = 0;
    return RCREG;
}

void STX(char a)
{
    TXREG = a;
    while((TRMT == 0) || (TXIF == 0));
    TXIF = 1;
}
unsigned  char void SRX()
{
    while(RCIF == 0);
    RCIF = 0;
    return RCREG;
}