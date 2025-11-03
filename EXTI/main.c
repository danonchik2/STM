
#include "RccConfig.h"

void GPIO_Config (void)
{
	RCC->AHB1ENR |= (1<<0);
	
	GPIOA->MODER &= ~(3<<2);
	
	GPIOA->PUPDR |= (1<<2);
}
	
	void Interrupt_Config (void) {
		
	RCC->APB2ENR |= (1<<14);
	SYSCFG->EXTICR[0] &= ~(15<<4);
		
	EXTI->IMR |= (1<<1);
		
	EXTI->RTSR |= (1<<1);
	EXTI->FTSR &= ~(1<<1);
		
	NVIC_SetPriority (EXTI1_IRQn, 1);
		
	NVIC_EnableIRQ (EXTI1_IRQn);
	}
	
	int flag = 0;
	int count = 0;
	
	void delay (uint32_t time) {
	while (time--)
	{}
	}
	
	void EXTI1_IRQHandler (void) {
	
		if (EXTI->PR & (1<<1)) {
		
			EXTI->PR |= (1<<1);
			flag = 1;
		}
	}


int main () {
	
	
	SysClockConfig ();
	GPIO_Config ();
	Interrupt_Config ();

while (1) {
 if (flag) {
	 delay(100000);
   count++;
   flag = 0;
 }
}
	
}