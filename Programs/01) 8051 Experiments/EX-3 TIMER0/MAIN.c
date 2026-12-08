#include <TIMER.h>

int main ()
	{
		led=0x00;
		while (1)
			{
				delay (200);
				led=0xFF; // 1111 1111
				delay (200);
				led=0x00; // 0000 0000
			}
	}