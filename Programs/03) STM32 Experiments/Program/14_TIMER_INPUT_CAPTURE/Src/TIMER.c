#include "TIMER.h"

#define GPIOAEN  (1U<<0)
#define AFR5_TIM  (1U<<20)
#define AFR6_TIM  (1U<<25)

#define TIM2EN  (1U<<0)
#define TIM3EN  (1U<<1)
#define CR1_CEN  (1U<<0)
#define OC_TOGGLE  (1U<<4) | (1U<<5)
#define CCER_CC1E  (1U<<0)

#define CCER_CC1S  (1U<<0)

void TIM2_1HZ_INIT()
{
	/* Enable clock access to timer 2 */
	RCC->APB1ENR |= TIM2EN;
	/* Set Pre scalar Value */
	TIM2->PSC = 1600 - 1 ;
	/* Set Auto Reload Register */
	TIM2->ARR = 10000 - 1 ;
	/* Clear Counter */
	TIM2->CNT = 0;
	/* Enable Timer */
	TIM2->CR1 = CR1_CEN;
}

void TIM2_PA5_OUTPUT_COMPARE()
{
	/* Enable clock access to GPIOA */
	RCC->AHB1ENR |= GPIOAEN;

	/* Set PA5 to Alternate Function mode */
	GPIOA->MODER &= ~(1U << 10);
	GPIOA->MODER |= (1U << 11);

	/* Set Alternate function type to TIM2_CH1 */
	GPIOA->AFR[0] = AFR5_TIM;

	/* Enable clock access to timer 2 */
	RCC->APB1ENR |= TIM2EN;
	/* Set Pre scalar Value */
	TIM2->PSC = 16000 - 1 ;
	/* Set Auto Reload Register */
	TIM2->ARR = 2000 - 1 ;

	/* Out Compare toggle mode */
	TIM2->CCMR1 = OC_TOGGLE;

	/* Enable Tim2 Ch1 in compare mode */
	TIM2->CCER |= CCER_CC1E;

	/* OUTPUT COMPARE VALUE*/
	TIM2->CCR1 = 1000;

	/* Clear Counter */
	TIM2->CNT = 0;

	/* Enable Timer */
	TIM2->CR1 = CR1_CEN;
}

void TIM3_PA6_INPUT_CAPTURE()
{
	/* Enable clock access to GPIOA */
	RCC->AHB1ENR |= GPIOAEN;

	/* Set PA6 to Alternate Function mode */
	GPIOA->MODER &= ~(1U << 12);
	GPIOA->MODER |= (1U << 13);

	/* Set PA6 Alternate function type to TIM3_CH1 */
	GPIOA->AFR[0] = AFR6_TIM;

	/* Enable clock access to timer 3 */
	RCC->APB1ENR |= TIM3EN;

	/* Set Pre-scalar Value */
	TIM3->PSC = 16000 - 1 ;

	/* Set CH1 to capture at every edge */
	TIM3->CCMR1 = CCER_CC1S;

	/* Set CH1 to capture at raising edge */
	TIM3->CCER |= CCER_CC1E;

	/* Enable TIM3 */
	TIM3->CR1 |=  CR1_CEN;

}
