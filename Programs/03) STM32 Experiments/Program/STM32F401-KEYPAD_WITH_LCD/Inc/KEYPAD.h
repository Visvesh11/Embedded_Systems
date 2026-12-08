#ifndef KEYPAD_H_
#define KEYPAD_H_

#include"stm32f401xe.h"
#include"LCD16X2.h"

// OUTPUT PIN 0 - PIN 3
#define R1  GPIO_ODR_OD0
#define R2  GPIO_ODR_OD1
#define R3  GPIO_ODR_OD2
#define R4  GPIO_ODR_OD3

// INPUT PIN 4 - PIN 7
#define C1  GPIO_IDR_ID4
#define C2  GPIO_IDR_ID5
#define C3  GPIO_IDR_ID6
#define C4  GPIO_IDR_ID7

void KEYPAD_INIT();

void ROW1();
void ROW2();
void ROW3();
void ROW4();


#endif /* KEYPAD_H_ */
