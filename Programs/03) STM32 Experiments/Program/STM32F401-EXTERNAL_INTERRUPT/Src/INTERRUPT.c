#include"INTERRUPT.h"

void EXTI0()
{
	__disable_irq(); //  Disable Global Interrupt

    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN; // Enable EXT IT - external Interrupt

    SYSCFG->EXTICR[0] &= ~(0xFUL<<0);

   	EXTI->IMR |= (1U<<0); // Interrupt request from line x is not masked

   	EXTI->FTSR |= (1U<<0); // Falling trigger enabled (for Event and Interrupt) for input line.

   	NVIC_EnableIRQ(EXTI0_IRQn); //  Enable EXTI0 line in NVIC

   	__enable_irq(); // Enable Global Interrupt
}
