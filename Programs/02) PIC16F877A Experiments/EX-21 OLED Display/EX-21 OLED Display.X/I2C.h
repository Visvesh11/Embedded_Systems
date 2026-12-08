#define _XTAL_FREQ 20000000

void I2C_master_init();
void I2C_master_wait();
void I2C_master_start();
void I2C_master_repeated_start();
void I2C_master_stop();
void I2C_master_write(unsigned d);
unsigned short I2C_master_read(long unsigned short a);


void I2C_master_init()
{
    SSPCON  = 0x28;
    SSPCON2 = 0x00;
    SSPSTAT = 0x00;
    SSPADD  = 0X3F;
    TRISC3  = 1;        
    TRISC4  = 1;
}

void I2C_master_wait()
{
  while ((SSPSTAT & 0x04) || (SSPCON2 & 0x1F));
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

void I2C_master_write(unsigned d)
{
  I2C_master_wait();
  SSPBUF = d;
}

unsigned short I2C_master_read(long unsigned short a)
{
  unsigned long int temp;
  I2C_master_wait();
  RCEN = 1;
  I2C_master_wait();
  temp = SSPBUF;
  I2C_master_wait();
  ACKDT = (a)?0:1;
  ACKEN = 1;
  RCEN=0;
  return temp;
}