#define _XTAL_FREQ 20000000

#define SS1 RB0
#define SS2 RB1
#define SCK RC3
#define SDI RC4
#define SDO RC5

unsigned int my_data;

void SPI_master_init();
void SPI_slave_init();
void SPI_master(unsigned char a);
unsigned char SPI_slave();

void SPI_master_init()
{
    TRISBbits.TRISB0  = 0;
    TRISBbits.TRISB1  = 0;    
    TRISCbits.TRISC3  = 0;
    TRISCbits.TRISC4  = 1;
    TRISCbits.TRISC5  = 0;
    SSPCON            = 0X20;
    SSPSTAT           = 0X00;
    SS1               = 1;
    SS2               = 1;
    __delay_ms(10);
}

void SPI_slave_init()
{
    TRISBbits.TRISB0  = 0;
    TRISBbits.TRISB1  = 0;    
    TRISCbits.TRISC3  = 0;
    TRISCbits.TRISC4  = 1;
    TRISCbits.TRISC5  = 0;
    SSPCON            = 0X24;
    SSPSTAT           = 0X00;    
}

void SPI_master(unsigned char a)
{
    SSPBUF  = a;
    while(SSPIF == 0);
    SSPIF   = 0;
}

unsigned char SPI_slave()
{
    while(SSPOV == 0 || SSPIF == 0);
    SSPOV   = 0;
    SSPIF   = 0;
    return SSPBUF;
}
