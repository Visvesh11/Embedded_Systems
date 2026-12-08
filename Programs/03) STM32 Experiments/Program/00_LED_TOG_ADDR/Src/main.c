// WHERE PIN CONNECTED LED
// LED IS CONNECTED TO PORT - A PIN - 5

/* STEP 1 - Set Peripheral Base */
#define PERI_BASE  (0x40000000UL) // UL -unsigned long

/* STEP 2 - Set AHB1 Base */
#define AHB1_OFFSET  (0x00020000UL)
#define AHB1_BASE  (PERI_BASE  + AHB1_OFFSET) // 0X 4002 0000

/* STEP 3 - Set GPIOx Base */
#define GPIOA_OFFSET  (0x00UL)
#define GPIOA_BASE  (AHB1_BASE + GPIOA_OFFSET) // 0X 4002 0000

/* STEP 4 - Set RCC (Reset Clock Control) Base */
#define RCC_OFFSET  (0x3800UL)// RCC - Reset clock and control
#define RCC_BASE  (AHB1_BASE + RCC_OFFSET) // 0X 4002 3800

/* STEP 5 - Enable AHB1 clock source from RCC */
#define AHB1ENR_OFFSET  (0X30UL)
#define RCC_AHB1ENR  (*(volatile unsigned int *) (RCC_BASE + AHB1ENR_OFFSET)) // 0X 4002 3830  - 0B 0100 0000 0000 0010 0011 1000 0011 0000

/* STEP 6 - Enable Clock for GPIOx from AHB1ENR */
/* GPIOAEN is in bit 0 */

#define GPIOAEN  (0x01UL<<0U) // 0b 0000 0000 0000 0000 0000 0000 0000 0001

/* Configure IO registers */
/* 1. Direction Register - Used to set pin either input or output */
/* 2. Data register - Used to store essential data */

/* STEP 7 - Set base for Mode register from GPIOx register */
#define MODER_OFFSET  (0X00UL)
#define GPIOA_MODER  (*(volatile unsigned int *) (GPIOA_BASE + MODER_OFFSET)) // 0X 4002 0000

/*
 * BIT 10 - 1
 * BIT 11 - 0
*/

/* STEP 8 - Set base for Output Data register from GPIOx register */
#define ODR_OFFSET  (0X14UL)
#define GPIOA_ODR  (*(volatile unsigned int *) (GPIOA_BASE + ODR_OFFSET)) // 0X 4002 0014

/* STEP 9 - Set PA5 from ODR */
#define PA5  (1U << 5)
#define LED_PIN  PA5


int main(void)
{
	int i;
	// 1 - Enable clock pin
	RCC_AHB1ENR |= GPIOAEN;
	/*
	 * RCC_AHB1ENR = 0b 0100 0000 0000 0010 0011 1000 0011 0000 +
	 * GPIOAEN     = 0b 0000 0000 0000 0000 0000 0000 0000 0001
--------------------------------------------------------------------------------------------------------
	 * RCC_AHB1ENR = 0b 0100 0000 0000 0010 0011 1000 0011 0001
	 */

	// 2 - Set PA5 as output

	GPIOA_MODER |= (1U << 10);    // Set bit 10 to 1 // 0b 0000 0000 0000 0000 0000 0010 0000 0000
	GPIOA_MODER &=~(1U << 11);    // Set bit 11 to 0 // 0b 1111 1111 1111 1111 1111 1011 1111 1111
	                              // RESULT          // 0b 0000 0000 0000 0000 0000 0010 0000 0000

	//GPIOA_MODER |= (0X5555UL << 0U) 0101 0101 0101 0101
	while(1)
	{
		// 3 - Set Pin A5 HIGH
		// 4 - Toggle Pin A5
		GPIOA_ODR |= LED_PIN;
		for(i=0; i<1000000; i++);
		GPIOA_ODR &= ~LED_PIN;
		for(i=0; i<1000000; i++);
	}
}
