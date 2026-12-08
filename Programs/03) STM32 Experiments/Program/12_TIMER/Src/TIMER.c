#include "TIMER.h"

#define TIM2EN  (1U<<0)
#define CR1_CEN  (1U<<0)

void TIM2_1HZ_INIT()
{
	/* Enable clock access to timer 2 */
	RCC->APB1ENR |= TIM2EN;

	/* Set Pre scalar Value */
	TIM2->PSC = 16000 - 1 ;// 16 00 00 00

	/* Set Auto Reload Register */
	TIM2->ARR = 2000 ;

	/* Clear Counter */
	TIM2->CNT = 0;

	/* Enable Timer */
	TIM2->CR1 = CR1_CEN;

	/* Wait for UIF */
	while(!(TIM2->SR & SR_UIF));

	/* Clear UIF */
	TIM2->SR &= ~SR_UIF;
}
