#include"TIMER.h"

int timestamp;

/* Set up: Connect a Jumper wire from PA5 to PA6 */
int main(void)
{
	TIM2_PA5_OUTPUT_COMPARE();
	TIM3_PA6_INPUT_CAPTURE();
	while(1)
	{
		/* Wait until edge is capture */
		while(!(TIM3->SR & SR_CC1IF));

		/* Read captured value */
		timestamp = TIM3->CCR1;


	}
}
