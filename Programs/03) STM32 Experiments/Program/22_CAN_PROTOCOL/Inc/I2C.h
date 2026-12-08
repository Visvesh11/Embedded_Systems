#ifndef I2C_H_
#define I2C_H_

#include "stm32f446xx.h"
#include "stdint.h"

#define I2C_WRITE_ADDRESS (0xA0UL)
#define I2C_READ_ADDRESS (0xA1UL)

void I2C_CONFIGURATION();

void START();
void STOP();
void RESTART();
void WRITE_DATA(uint8_t data);
void WRITE_ADDRESS(uint16_t data);

void WRITE_TO_EEPROM(uint16_t MSB,  uint8_t BYTE);
uint8_t READ_FROM_EEPROM(uint16_t MSB);

#endif
