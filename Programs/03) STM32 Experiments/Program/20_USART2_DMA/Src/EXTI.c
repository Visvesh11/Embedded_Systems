#include"EXTI.h"

#define GPIOCEN  (1U<<2)
#define SYSCFGEN  (1U<<14)

void PC13_EXTI_INIT()
{
	/* Disable Global Interrupt */
	__disable_irq();

	/* Enable clock access for GPIOC */
	RCC->AHB1ENR |= GPIOCEN;

	/* Set PC13 as Input */
	GPIOC->MODER &= ~(1U<<26);
	GPIOC->MODER &= ~(1U<<27);

	/* Enable clock access for SYSCFG */
	RCC->APB2ENR |= SYSCFGEN;

	/* Select PORTC for for EXTI13 */
	SYSCFG->EXTICR[3] &= ~(1U<<4);
	SYSCFG->EXTICR[3] |= (1U<<5);
	SYSCFG->EXTICR[3] &= ~(1U<<6);
	SYSCFG->EXTICR[3] &= ~(1U<<7);

	/* Unmask EXTI13 */
	EXTI->IMR |= (1U<<13);

	/* Select falling edge trigger*/
	EXTI->FTSR |= (1U<<13);

	/* Enable EXTI13 line in NVIC */
	NVIC_EnableIRQ(EXTI15_10_IRQn);

	/* Enable Global Interrupt */
	__enable_irq();
}
