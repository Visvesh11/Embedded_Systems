#include"I2C.h"

// PINOUT
// PB8 - SCL
// PB9 - SDA
#define TRISE_TIME          17
// 16MHz +1 = 17
#define SM100KHz          80
// TPCLK => 16MHz => 1/16 => 0.0625 us => 62.5 ns

// Standard mode
// Standard mode => 100KHz => 1/100 => 0.01 ms => 0.01 * 1000 * 1000 => 10000 ns
// THIGH && TLOW => 5000 ns
// THIGH => CCR * TPCLK
// CCR => THIGH / TPCLK => 5000 / 62.5 => 80
// TLOW => CCR * TPCLK
// CCR => TLOW / TPCLK => 5000 / 62.5 => 80

// Fast mode
// Fast mode => 400KHz => 1/400 => 0.0025 ns => 0.0025 * 1000 * 1000 => 2500 ns
// TRSCL => 300 ns
// TWSCLH => 0.6 us => 0.6 * 1000 => 600 ns
// TWSCLL => 1.3 us => 1.3 * 1000 => 1300 ns
// THIGH => TRSCL + TWSCLH => 300 + 600 => 900 ns
// TLOW => TRSCL + TWSCLL => 300 + 1300 => 1600 ns

// DUTY => 0
// THIGH => CCR * TPCLK
// CCR => THIGH / TPCLK => 900 / 62.5 => 14.4
// TLOW => 2 * CCR * TPCLK =>
// CCR => TLOW / ( 2 * TPCLK ) => 1600 / ( 2 * 62.5 ) => 12.8

// DUTY = 1
// THIGH = 9 * CCR * TPCLK
// CCR => THIGH / ( 9 * TPCLK ) => 900 / ( 9 * 62.5 ) =>  1.6
// TLOW = 16 * CCR * TPCLK
// CCR => TLOW / ( 16 * TPCLK ) => 1600 / ( 16 * 62.5 ) =>  1.6
void I2C_CONFIGURATION()
{
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
	GPIOB->MODER |= (GPIO_MODER_MODER8_1 | GPIO_MODER_MODER9_1);
	GPIOB->OTYPER |= ((0X1UL<<8) | (0X1UL<<9));
	GPIOB->PUPDR |= ((0X1UL<<16U) | (0X1UL<<18U));
	GPIOB->AFR[1] |= (4 << 0) | (4 << 4); // AF4 for I2C1

	RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
	I2C1->CR1 |= I2C_CR1_SWRST;
	I2C1->CR1 &= ~I2C_CR1_SWRST;
	I2C1->CR1 = 0;
	I2C1->CR2 = (1U<<4);
	I2C1->CCR = SM100KHz;
	I2C1->TRISE = TRISE_TIME;
	I2C1->CR1 |= I2C_CR1_PE;
}

void START()
{
	I2C1->CR1 |= I2C_CR1_START;
}

void STOP()
{
	I2C1->CR1 |= I2C_CR1_STOP;
}

void RESTART()
{
	I2C1->CR1 |= I2C_CR1_START;
}

void WRITE_TO_EEPROM(uint16_t MSB,  uint8_t BYTE)
{
	START();
	while (!(I2C1->SR1 & I2C_SR1_SB));

	I2C1->DR = I2C_WRITE_ADDRESS;
	while (!(I2C1->SR1 & I2C_SR1_ADDR));
	(void)I2C1->SR2;

	I2C1->DR = ((MSB>>8)&0XFF);
	while (!(I2C1->SR1 & I2C_SR1_BTF));

	I2C1->DR = MSB & 0xFF;
	while (!(I2C1->SR1 & I2C_SR1_BTF));

	I2C1->DR = BYTE;
	while (!(I2C1->SR1 & I2C_SR1_BTF));

	I2C1->DR = 'g';
	while (!(I2C1->SR1 & I2C_SR1_BTF));

	STOP();
}

uint8_t READ_FROM_EEPROM(uint16_t MSB)
{
	START();
	while (!(I2C1->SR1 & I2C_SR1_SB));

	I2C1->DR = I2C_WRITE_ADDRESS;
	while (!(I2C1->SR1 & I2C_SR1_ADDR));
	(void)I2C1->SR2;

	I2C1->DR = ((MSB>>8)&0XFF);
	while (!(I2C1->SR1 & I2C_SR1_BTF));

	I2C1->DR = MSB & 0xFF;
	while (!(I2C1->SR1 & I2C_SR1_BTF));

	RESTART();
	while (!(I2C1->SR1 & I2C_SR1_SB));

	I2C1->DR = (I2C_READ_ADDRESS | ((MSB>>8)&0X07));
	while (!(I2C1->SR1 & I2C_SR1_ADDR));
	(void)I2C1->SR2;

    while (!(I2C1->SR1 & I2C_SR1_RXNE));
    uint8_t read_data = I2C1->DR;

    STOP();

	return read_data;
}
