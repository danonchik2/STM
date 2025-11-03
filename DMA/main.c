// receive data via UART in circular mode
#include "stm32f4xx.h"

#include "string.h"     


void Uart2Config (void) {

	RCC->APB1ENR |= (1<<17);   // Enable USART2 Clock
	RCC->APB2ENR |= 1<<2;  // Enable GPIOA CLOCK
	
	GPIOA->MODER |= (2<<4); //af
	GPIOA->MODER |= (2<<6);//af
	
	GPIOA->OSPEEDR |= (3<<4); //speed
	GPIOA->OSPEEDR |= (3<<6);//speed
	
	GPIOA->AFR[0] |= (7<<8);
	GPIOA->AFR[0] |= (7<<12);

	USART2->CR1 |= (1<<13);
	USART2->BRR = (13<<0) | (22<<4);

  USART2->CR1 = (1<<2);
	USART2->CR1 = (1<<3);
	
	USART2->CR3 |= (1<<6); //EN DMA for receive
	
	USART2->CR1 |= (1<<2); //RE= 1  EN RECIEVER
	USART2->CR1 |= (1<<3); //TE= 1 EN TRANSMITTER

}


void DMA_Init (void) {

	// 1. Enable DMA1 Clock
	RCC->AHB1ENR |= (1<<21);
	
	DMA1_Stream4->CR |=  (4 << 25); //channel 4
	
	DMA1_Stream4->CR |= (1<<1) | (1<<2) | (1<<3); // iterrupts
	
	DMA1_Stream4->CR &= ~(0b11<<6); // peripheral to mode
	
	DMA1_Stream4->CR |= (1<<8); // circular mode
	
	DMA1_Stream4->CR |= (1<<10); // memory increment mode
	
	DMA1_Stream4->CR &= ~(3<<11); // peripheral size (8 bits)
	
	DMA1_Stream4->CR &= ~(3<<13); // memory size (8 bits)
	
	DMA1_Stream4->CR &= ~(3<<16); // priority level low
}


void DMA_Config (uint32_t srcAdd, uint32_t destAdd, uint32_t datasize) {

	DMA1_Stream4->PAR = srcAdd;
	
	DMA1_Stream4->M0AR  = destAdd;
	
	DMA1_Stream4->NDTR = datasize;

	DMA1_Stream4->CR |= (1<<0);

}

#define RXSIZE 20
uint8_t RxBuf[20];
uint8_t MainBuf[50];

uint8_t indx = 0;

void DMA1_Stream4_IRQHandler() {
	
	if ((DMA1->HISR)&(1<<22)) //if half transfer complete interrupt is set
	{
		memcpy (&MainBuf[indx], &RxBuf[0], RXSIZE/2);
		DMA1->HIFCR |= (1<<22);
		indx = indx+(RXSIZE/2);
		if (indx > 49) indx = 0; 
	}
	if ((DMA1->HISR)&(1<<21)) //if transfer complete interrupt is set
	{
		memcpy (&MainBuf[indx], &RxBuf[RXSIZE/2], RXSIZE/2);
		DMA1->HIFCR |= (1<<21);
		indx = indx+(RXSIZE/2);
		if (indx > 49) indx = 0; 
	}
}


int main () 
	
{
	SystemInit();

	Uart2Config ();
	
	DMA_Init ();
	
	NVIC_SetPriority(DMA1_Stream4_IRQn, 1);
	NVIC_EnableIRQ(DMA1_Stream4_IRQn);
	
	DMA_Config ((uint32_t) &USART2->DR, (uint32_t) RxBuf, RXSIZE);

while (1) {


}

}