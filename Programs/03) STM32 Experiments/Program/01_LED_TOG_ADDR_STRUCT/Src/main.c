#include<stdint.h>
#define PERI_BASE  (0x40000000UL)

#define AHB1_OFFSET  (0x00020000UL)
#define AHB1_BASE  (PERI_BASE  + AHB1_OFFSET)

#define GPIOA_OFFSET  (0x0000Ul)
#define GPIOA_BASE  (AHB1_BASE + GPIOA_OFFSET)

#define RCC_OFFSET  (0x3800UL)
#define RCC_BASE  (AHB1_BASE + RCC_OFFSET)

typedef struct
{
	volatile uint32_t CR;  //0X00
	volatile uint32_t PLLCFGR;  //0X04
	volatile uint32_t CFGR;  //0X08
	volatile uint32_t CIR;  //0X0C
	volatile uint32_t AHB1RSTR;  //0X10
	volatile uint32_t AHB2RSTR;  //0X14
	volatile uint32_t AHB3RSTR;  //0X18
	volatile uint32_t DUMMY1;
	volatile uint32_t APB1RSTR;  //0X20
	volatile uint32_t APB2RSTR;  //0X24
	volatile uint32_t DUMMY2[2];
	volatile uint32_t AHB1ENR;  //0X30
	volatile uint32_t AHB2ENR;
	volatile uint32_t AHB3ENR;
	volatile uint32_t DUMMY3;
	volatile uint32_t APB1ENR;
	volatile uint32_t APB2ENR;
	volatile uint32_t DUMMY4[2];
	volatile uint32_t AHB1LPENR;
	volatile uint32_t AHB2LPENR;
	volatile uint32_t AHB3LPENR;
	volatile uint32_t DUMMY5;
	volatile uint32_t APB1LPENR;
	volatile uint32_t APB2LPENR;
	volatile uint32_t DUMMY6[2];
	volatile uint32_t BDCR;
	volatile uint32_t CSR;
	volatile uint32_t DUMMY7[2];
	volatile uint32_t SSCGR;
	volatile uint32_t PLLI2SCFGR;
	volatile uint32_t PLLSAICFGR;
	volatile uint32_t DCKCFGR;
	volatile uint32_t CKGATENR;
	volatile uint32_t DCKCFGR2;
}RCC_TYPEDEF;

typedef struct
{
	volatile uint32_t MODER;        // 0B 0000 0000 0000 0000 0000 0000 0000 0000
	volatile uint32_t OTYPER;       // 0B 0000 0000 0000 0000 0000 0000 0000 0100
	volatile uint32_t OSPEEDER; // 0B 0000 0000 0000 0000 0000 0000 0000 1000
	volatile uint32_t PUPDR;         // 0B 0000 0000 0000 0000 0000 0000 0000 1100
	volatile uint32_t IDR;
	volatile uint32_t ODR;
	volatile uint32_t BSRR;
	volatile uint32_t LCKR;
	volatile uint32_t AFR[2];
}GPIO_TYPEDEF;

#define RCC       ((RCC_TYPEDEF*) RCC_BASE)
#define GPIOA   ((GPIO_TYPEDEF*) GPIOA_BASE)
#define GPIOB   ((GPIO_TYPEDEF*) GPIOB_BASE)

#define GPIOAEN  (1U<<0)

#define PA5  (1U << 5)
#define LED_PIN  PA5

int main(void)
{
	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER |= (1U << 10);
	GPIOA->MODER &=~(1U << 11);

	while(1)
	{

		GPIOA->ODR ^= LED_PIN;
		for(uint32_t i=0; i<16000000; i++);
	}
}
