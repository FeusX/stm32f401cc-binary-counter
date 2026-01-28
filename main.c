#include <stdint.h>

// ODR means output data register
// RCC is reset and clock control

#define RCC_BASE      0x40023800UL
#define GPIOB_BASE    0x40020400UL

#define RCC_AHB1ENR   (*(volatile uint32_t *)(RCC_BASE + 0x30))

#define GPIOB_MODER   (*(volatile uint32_t *)(GPIOB_BASE + 0x00))
#define GPIOB_ODR     (*(volatile uint32_t *)(GPIOB_BASE + 0x14))

int main(void)
{
	uint8_t counter = 0;
	
  RCC_AHB1ENR |= (1 << 1);                                                                                       // wake the port b
	 
	GPIOB_MODER &= ~( (3 << (3 << 1)) | (3 << (4 << 1)) | (3 << (5 << 1)) | (3 << (6 << 1)) | 
	                  (3 << (7 << 1)) | (3 << (8 << 1)) | (3 << (9 << 1)) | (3 << (15 << 1)) );                    // clear port b

	GPIOB_MODER |= ( (1 << (3 << 1)) | (1 << (4 << 1)) | (1 << (5 << 1)) | (1 << (6 << 1)) |
									 (1 << (7 << 1)) | (1 << (8 << 1)) | (1 << (9 << 1)) | (1 << (15 << 1)) );                     // set port b pins to output

	while(1)
	{
		(counter & 0x01) ? (GPIOB_ODR |= (1 << 15)) : (GPIOB_ODR &= ~(1 << 15));
		(counter & 0x02) ? (GPIOB_ODR |= (1 << 3)) : (GPIOB_ODR &= ~(1 << 3));
		(counter & 0x04) ? (GPIOB_ODR |= (1 << 4)) : (GPIOB_ODR &= ~(1 << 4));
		(counter & 0x08) ? (GPIOB_ODR |= (1 << 5)) : (GPIOB_ODR &= ~(1 << 5));
		(counter & 0x10) ? (GPIOB_ODR |= (1 << 6)) : (GPIOB_ODR &= ~(1 << 6));
		(counter & 0x20) ? (GPIOB_ODR |= (1 << 7)) : (GPIOB_ODR &= ~(1 << 7));
		(counter & 0x40) ? (GPIOB_ODR |= (1 << 8)) : (GPIOB_ODR &= ~(1 << 8));
		(counter & 0x80) ? (GPIOB_ODR |= (1 << 9)) : (GPIOB_ODR &= ~(1 << 9));	
			
		for(volatile int32_t i = 0; i < 500000; i++) __asm("nop");

		counter++;
	}
}
