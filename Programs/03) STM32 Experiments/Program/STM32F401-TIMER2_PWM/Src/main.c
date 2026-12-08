#include"TIMER2.h"

int main()
{
	TIMER2_PWM();
	while(1)
	{
		TIMER2_PWM_INCREMENT();
		for(int i=0;i<1000000;i++);
		TIMER2_PWM_DECREMENT();
		for(int i=0;i<1000000;i++);
	}
}
