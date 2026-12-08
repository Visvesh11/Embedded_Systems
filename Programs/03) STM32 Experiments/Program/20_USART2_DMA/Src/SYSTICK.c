#include"SYSTICK.h"

#define SYSTICK_LOAD_VALUE           16000
#define SYST_CSR_ENABLE                  (1U<<0)
#define SYST_CSR_CLKSOURCE           (1U<<2)
#define SYST_CSR_COUNTFLAG          (1U<<16)

void SYSTICKDELAYMS(int a)
{
	/* Configure SysTick */
	SysTick->LOAD = SYSTICK_LOAD_VALUE;

	/* Clear SysTick Current Value register */
	SysTick->VAL = 0;

	/* Enable SysTick and Select Internal Clock Source */
	SysTick->CTRL = SYST_CSR_CLKSOURCE | SYST_CSR_ENABLE ;

	for(int i=0; i<a; i++)
	{
		while((SysTick->CTRL & SYST_CSR_COUNTFLAG) == 0);
	}
	SysTick->CTRL = 0;
}
