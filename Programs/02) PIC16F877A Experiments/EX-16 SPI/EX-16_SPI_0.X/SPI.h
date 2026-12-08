

#define _XTAL_FREQ 20000000

#define SS1 RB0
#define SS2 RB1
#define SCK RC3
#define MISO RC4
#define MOSI RC5

void SPI_MASTER_INIT();
void SPI_MTX(unsigned char a);
unsigned char SPI_MRX();

void SPI_MASTER_INIT()
{
    TRISBbits.TRISB0  = 0;
    TRISBbits.TRISB1  = 0;
    
    TRISCbits.TRISC3  = 0;
    TRISCbits.TRISC4  = 1;
    TRISCbits.TRISC5  = 0;
    
    SS1=1;
    SS2=1;
    
    SSPCON          = 0X20;
    
    SSPSTAT         = 0x00; 
}

void SPI_MTX(unsigned char a)
{
    SSPBUF  = a;
    while(SSPIF == 0);
    SSPIF   = 0;
}

unsigned char SPI_MRX()
{
    while(SSPIF == 0);
    SSPIF   = 0;
    return SSPBUF;
}