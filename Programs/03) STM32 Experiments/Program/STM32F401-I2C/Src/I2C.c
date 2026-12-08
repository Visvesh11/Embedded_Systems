#include"I2C.h"
#include"LCD16X2.h"

void I2C_CONFIGURATION()
{
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

	GPIOB->MODER |= ((0x1UL<<19U) | (0x1UL<<17U));
	GPIOB->MODER &= ~((0x1UL<<18U) | (0x1UL<<16U));

	GPIOB->OTYPER |= ((0X1UL<<8) | (0X1UL<<9));

	GPIOB->PUPDR |= ((0X1UL<<16U) | (0X1UL<<18U));

	GPIOB->AFR[1] |= (0X4UL<<0U) | (0X4UL<<4U); // AF4 for I2C1

	RCC->APB1ENR |= (0X1UL<<21U);
	I2C1->CR1 = 0;
	I2C1->CR2 = (0X1UL<<4U); // 0000 0000 0001 0000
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

	I2C1->DR = '@';
	while (!(I2C1->SR1 & I2C_SR1_BTF));

	STOP();
}

uint8_t READ_FROM_EEPROM(uint16_t MSB)
{
	uint8_t read_data;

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

	I2C1->DR = I2C_READ_ADDRESS;
	while (!(I2C1->SR1 & I2C_SR1_ADDR));
	(void)I2C1->SR2;

	for(int i=0; i<1000; i++);
    while (!(I2C1->SR2 & I2C_SR2_BUSY));
    read_data = I2C1->DR;

    STOP();

	return read_data;
}
