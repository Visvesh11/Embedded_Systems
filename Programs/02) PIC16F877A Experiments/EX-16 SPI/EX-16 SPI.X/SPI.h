#define _XTAL_FREQ 20000000

#define SS1 RC0
#define SS2 RC1
#define SCK RC3
#define SDI RC4
#define SDO RC5

unsigned int my_data;

void SPI_Master_init();
void SPI_Master_data(unsigned char a);

void SPI_write_byte(unsigned char MSB, unsigned char LSB, unsigned char DATA);
void SPI_write_page(unsigned char MSB, unsigned char LSB);
void SPI_read_byte(unsigned char MSB, unsigned char LSB);
void SPI_clear();

void SPI_Master_init()
{
    TRISC       = 0X10; // 0001 0000
    SSPCON      = 0X20; // 0010 0000
    SSPSTAT     = 0x00;
}

void SPI_Master_data(unsigned char a)
{
    SSPBUF  = a;
    while(SSPIF == 0);
    SSPIF   = 0;
}

void SPI_write_byte(unsigned char MSB, unsigned char LSB, unsigned char DATA)
{
    SS1     = 1;
    __delay_ms(1);

    SS1     = 0;
    SPI_Master_data(0x06);//Set the write enable latch (enable write operations)
    SS1     = 1;

    __delay_ms(1);

    SS1     = 0;
    SPI_Master_data(0x02);//Write Instruction
    SPI_Master_data(MSB);
    SPI_Master_data(LSB);
    SPI_Master_data(DATA);
    SS1     = 1;

    __delay_ms(1);

    SS1     = 0;
    SPI_Master_data(0x04);//Reset the write enable latch (enable write operations)
    SS1     = 1;
}

void SPI_write_page(unsigned char MSB, unsigned char LSB)
{
    unsigned int i;
    SS1     = 1;
    __delay_ms(10);

    SS1     = 0;
    SPI_Master_data(0x06);
    SS1     = 1;

    __delay_ms(10);

    SS1     = 0;
    SPI_Master_data(0x02);
    SPI_Master_data(MSB);
    SPI_Master_data(LSB);
    for(i = 'a'; i <= 'z'; i++)
    {
        SPI_Master_data(i);
    }
    SS1     = 1;

    __delay_ms(10);

    SS1     = 0;
    SPI_Master_data(0x04);
    SS1     = 1;
    }

void SPI_read_byte(unsigned char MSB, unsigned char LSB)
{
    unsigned int i;
    SS1     = 1;
    __delay_ms(10);

    SS1     = 0;
    SPI_Master_data(0x06);
    SS1     = 1;

    __delay_ms(10);

    SS1     = 0;
    SPI_Master_data(0x03);
    SPI_Master_data(MSB);
    SPI_Master_data(LSB);
    for(i = 0; i < 26; i++)
    {
    SPI_Master_data(0x00);
    }
    SS1     = 1;

    __delay_ms(10);

    SS1     = 0;
    SPI_Master_data(0x04);
    SS1     = 1;
}
