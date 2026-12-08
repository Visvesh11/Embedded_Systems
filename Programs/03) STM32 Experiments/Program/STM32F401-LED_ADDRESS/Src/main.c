#define PERI_BASE  (0x40000000UL)

#define AHB1_OFFSET  (0x20000UL)
#define AHB1_BASE  (PERI_BASE  + AHB1_OFFSET)  // 0X4002 0000

#define GPIOA_OFFSET  (0x00UL)
#define GPIOA_BASE  (AHB1_BASE + GPIOA_OFFSET) // 0X4002 0000

#define RCC_OFFSET  (0x3800UL)
#define RCC_BASE  (AHB1_BASE + RCC_OFFSET)     // 0X4002 3800

#define AHB1ENR_OFFSET  (0X30UL)
#define RCC_AHB1ENR  (*(volatile unsigned int *) (RCC_BASE + AHB1ENR_OFFSET)) // 0X 4002 3830  - 0B 0100 0000 0000 0010 0011 1000 0011 0000

#define GPIOAEN (0X1UL<<0U)

#define MODER_OFFSET  (0X00UL)
#define GPIOA_MODER  (*(volatile unsigned int *) (GPIOA_BASE + MODER_OFFSET)) // 0X 4002 0000

#define MODER0_OUTPUT  (0X1UL<<0)
#define MODER1_OUTPUT  (0X1UL<<2)
#define MODER2_OUTPUT  (0X1UL<<4)
#define MODER3_OUTPUT  (0X1UL<<6)
#define MODER4_OUTPUT  (0X1UL<<8)
#define MODER5_OUTPUT  (0X1UL<<10)
#define MODER6_OUTPUT  (0X1UL<<12)
#define MODER7_OUTPUT  (0X1UL<<14)

#define ODR_OFFSET  (0X14UL)
#define GPIOA_ODR  (*(volatile unsigned int *) (GPIOA_BASE + ODR_OFFSET)) // 0X 4002 0014

#define PIN0 (0X1UL<<0)
#define PIN1 (0X1UL<<1)
#define PIN2 (0X1UL<<2)
#define PIN3 (0X1UL<<3)
#define PIN4 (0X1UL<<4)
#define PIN5 (0X1UL<<5)
#define PIN6 (0X1UL<<6)
#define PIN7 (0X1UL<<7)

int main()
{
	int i;
	RCC_AHB1ENR |= GPIOAEN;

	// 0X00
	GPIOA_MODER |= MODER0_OUTPUT;	// 0X01
	GPIOA_MODER |= MODER1_OUTPUT;	// 0X05
	GPIOA_MODER |= MODER2_OUTPUT;	// 0X15
	GPIOA_MODER |= MODER3_OUTPUT;	// 0X55
	GPIOA_MODER |= MODER4_OUTPUT;	// 0X155
	GPIOA_MODER |= MODER5_OUTPUT;	// 0X555
	GPIOA_MODER |= MODER6_OUTPUT;	// 0X1555
	GPIOA_MODER |= MODER7_OUTPUT;	// 0X5555

	while(1)
	{
		GPIOA_ODR |= PIN0;
		for(i=0; i<1000000; i++);
		GPIOA_ODR |= PIN1;
		for(i=0; i<1000000; i++);
		GPIOA_ODR |= PIN2;
		for(i=0; i<1000000; i++);
		GPIOA_ODR |= PIN3;
		for(i=0; i<1000000; i++);
		GPIOA_ODR |= PIN4;
		for(i=0; i<1000000; i++);
		GPIOA_ODR |= PIN5;
		for(i=0; i<1000000; i++);
		GPIOA_ODR |= PIN6;
		for(i=0; i<1000000; i++);
		GPIOA_ODR |= PIN7;
		for(i=0; i<1000000; i++);

		GPIOA_ODR &= ~PIN0;
		for(i=0; i<1000000; i++);
		GPIOA_ODR &= ~PIN1;
		for(i=0; i<1000000; i++);
		GPIOA_ODR &= ~PIN2;
		for(i=0; i<1000000; i++);
		GPIOA_ODR &= ~PIN3;
		for(i=0; i<1000000; i++);
		GPIOA_ODR &= ~PIN4;
		for(i=0; i<1000000; i++);
		GPIOA_ODR &= ~PIN5;
		for(i=0; i<1000000; i++);
		GPIOA_ODR &= ~PIN6;
		for(i=0; i<1000000; i++);
		GPIOA_ODR &= ~PIN7;
		for(i=0; i<1000000; i++);
	}
}
