#ifndef I2C_H_
#define I2C_H_

#include "stm32f401xe.h"
#include "stdint.h"

#define I2C_WRITE_ADDRESS (0xA0UL)
#define I2C_READ_ADDRESS (0xA1UL)

void I2C_CONFIGURATION();

void START();
void STOP();
void RESTART();

void WRITE_TO_EEPROM(uint16_t MSB,  uint8_t BYTE);
uint8_t READ_FROM_EEPROM(uint16_t MSB);

#endif
