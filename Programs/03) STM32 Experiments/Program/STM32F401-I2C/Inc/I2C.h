#ifndef I2C_H_
#define I2C_H_

#include "stm32f401xe.h"
#include "stdint.h"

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

#define I2C_WRITE_ADDRESS (0xA0UL)
#define I2C_READ_ADDRESS (0xA1UL)

void I2C_CONFIGURATION();

void START();
void STOP();
void RESTART();

void WRITE_TO_EEPROM(uint16_t MSB,  uint8_t BYTE);
uint8_t READ_FROM_EEPROM(uint16_t MSB);

#endif
