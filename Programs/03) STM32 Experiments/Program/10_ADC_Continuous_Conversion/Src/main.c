#include"ADC.h"
#include"USART2.h"

#define GPIOAEN  (1U<<0)
#define PA5  (1U << 5)
#define LED_PIN  PA5

uint32_t sensor;

int main(void)
{
	USART2_TX_RX_INIT();
	ADC_INIT();
	START_CONVERSION();
	while(1)
	{
		sensor |= ADC_READ();
		printf("Sensor value : %d \n \r",(int)sensor);
		for(int i =0; i<1000000; i++);
	}
}
