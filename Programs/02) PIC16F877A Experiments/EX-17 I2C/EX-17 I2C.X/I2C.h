#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = OFF
#pragma config LVP = ON
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#define _XTAL_FREQ 20000000

void I2C_master_init();
void I2C_master_wait();
void I2C_master_start();
void I2C_master_repeated_start();
void I2C_master_stop();

void I2C_master_write(unsigned char d);
unsigned short I2C_master_read(unsigned char a);


void I2C_master_init()
{
    SSPCON  = 0x28; // 0010 1000
    SSPCON2 = 0x00; // 0000 0000
    SSPSTAT = 0x00;
    SSPADD  = 0X19;
    TRISC3  = 1;
    TRISC4  = 1;
}

void I2C_master_wait()
{
  while ((SSPSTAT & 0x04) || (SSPCON2 & 0x1F));
  //     0X00 & 0X04     ||    0X00 & 0X1F
  //     ( 0000 0000 & 0000 0100 ) || ( 0000 0000 & 0001 1111 )
}

void I2C_master_start()
{
  I2C_master_wait();
  SEN = 1;
}

void I2C_master_repeated_start()
{
  I2C_master_wait();
  RSEN = 1;
}

void I2C_master_stop()
{
  I2C_master_wait();
  PEN = 1;
}

void I2C_master_write(unsigned char d)
{
  I2C_master_wait();
  SSPBUF = d;
}

unsigned short I2C_master_read(unsigned char a)
{
  unsigned char temp;
  I2C_master_wait();
  RCEN = 1;
  I2C_master_wait();
  temp = SSPBUF;
  I2C_master_wait();
  ACKDT = a;
  ACKEN = 1;
  RCEN=0;
  return temp;
}
