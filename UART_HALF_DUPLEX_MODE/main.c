
#include "RccConfig.h"
#include "stm32f4xx.h"
#include "stdio.h"

// USART FLAGS IN USARTx->SR
/* 
USART_SR_TXE - Transmit data register empty
USART_SR_TC - Transmission complete
USART_SR_RXNE - Read data register not empty
IDLE - idle line detected
*/

uint8_t RXdata[30];
int indx = 0;
uint8_t TXdata[25];
int isClicked = 0;

void USART1_Config () {
	
	RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
	
	USART1->BRR = SystemCoreClock / 115200; // baud rate
	
	//USART2->CR1 |= (1 << USART_CR1_TXEIE_Pos); // Transmit Data Register Empty Interrupt Enable
	
	//USART2->CR1 |= (1 << USART_CR1_TCIE_Pos); // Transmission complete interrupt enable
	
	//USART2->CR1 |= (1 << USART_CR1_RXNEIE_Pos); // Receive Data Register Not Empty Interrupt Enable
	
	USART1->CR1 |= USART_CR1_IDLEIE; // IDLE interrupt enable
	
	USART1->CR1 |= (1 << USART_CR1_TE_Pos); // transmitter en
	
	USART1->CR1 |= (1 << USART_CR1_RE_Pos); // receiver en
	
	USART1->CR3 |= USART_CR3_HDSEL; // HALF DUPLEX MODE
	
	NVIC_EnableIRQ (USART1_IRQn);
	
	USART1->CR1 |= (1 << USART_CR1_UE_Pos); // EN USART

}

void USART1_IRQHandler(){
	
	if (USART1->SR & USART_SR_IDLE){
	
	
	}
}

void USART_Send_Byte (uint8_t byte) {

	while (!(USART1->SR & USART_SR_TXE));
	USART1->DR = byte;
}

void USART_Send_String (char *str) {

    while (*str) {
        USART_Send_Byte(*str++);
    }

}


void Interrupt_Config (void)
{
	
	RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;  // Enable SYSCNFG
	
	SYSCFG->EXTICR[0] &= ~(0xf<<0);  //  configure EXTI1 line for PA0
	
	EXTI->IMR |= EXTI_IMR_MR0;  // Bit[0] = 1  - Disable the Mask on EXTI 0
	
	EXTI->RTSR |= EXTI_RTSR_TR0; // Rising Edge Trigger
	
	NVIC_SetPriority (EXTI0_IRQn, 0);  // Set Priority
	
	NVIC_EnableIRQ (EXTI0_IRQn);  // Enable Interrupt
	
}

void EXTI0_IRQHandler(void)
{
	/*
	1. Check the Pin, which trgerred the Interrupt
	2. Clear the Interrupt Pending Bit
*/
	
	if (EXTI->PR & EXTI_PR_PR0)    // If the PA1 triggered the interrupt
	{
		EXTI->PR |= EXTI_PR_PR0;
		if (isClicked == 0) {
		isClicked = 1; 
	}
	}
}

void GPIO_Config () {
	
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

	GPIOA->MODER |= (2 << GPIO_MODER_MODE9_Pos); // AF mode for PA9 (TX)
	
	GPIOA->AFR[1] |=  (7 << GPIO_AFRH_AFSEL9_Pos); // AF7
	
	GPIOA->MODER &= ~(3 << GPIO_MODER_MODE0_Pos); // mode input for PA0
	
	GPIOA->PUPDR |= (1 << GPIO_PUPDR_PUPD9_Pos); // PULL UP FOR PA9
	
	GPIOA->PUPDR |= (1 << GPIO_PUPDR_PUPD0_Pos); // PULL UP FOR PA0
	
	//GPIOA->OSPEEDR |= (3 << GPIO_OSPEEDR_OSPEED2_Pos) | (3 << GPIO_OSPEEDR_OSPEED3_Pos);

}

void USART1_EnableReceiver(void) {
    USART1->CR1 &= ~USART_CR1_TE; 
    USART1->CR1 |= USART_CR1_RE;  
}
void USART1_EnableTransmitter(void) {
    USART1->CR1 &= ~USART_CR1_RE; 
    USART1->CR1 |= USART_CR1_TE;  
}

int main () {
	
	SysClockConfig ();
	GPIO_Config();
	Interrupt_Config ();
	USART1_Config();
	
while (1) {
	if (isClicked == 1){
				indx++;
        sprintf((char*)TXdata, "Hello from reg %d\r\n", indx);

        USART1_EnableTransmitter();
        USART_Send_String((char*)TXdata);
        USART1_EnableReceiver();

        isClicked = 0;
	}
}
}