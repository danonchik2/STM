
#include "RccConfig_F446.h"
#include "Delay_F446.h"


void ADC_Init (void)
{
	
//1. Enable ADC and GPIO clock
	RCC->APB2ENR |= (1<<8);  // enable ADC1 clock
	RCC->AHB1ENR |= (1<<0);  // enable GPIOA clock
	
//2. Set the prescalar in the Common Control Register (CCR)	
	ADC->CCR |= 1<<16;  		 // PCLK2 divide by 4
	
//3. Set the Scan Mode and Resolution in the Control Register 1 (CR1)	
	ADC1->CR1 = (1<<8);    // SCAN mode enabled
	ADC1->CR1 &= ~(1<<24);   // 12 bit RES
	
//4. Set the Continuous Conversion, EOC, and Data Alignment in Control Reg 2 (CR2)
	ADC1->CR2 = (1<<1);     // enable continuous conversion mode
	ADC1->CR2 |= (1<<10);    // EOC after each conversion
	ADC1->CR2 &= ~(1<<11);   // Data Alignment RIGHT
	
//5. Set the Sampling Time for the channels	
	ADC1->SMPR2 &= ~((7<<3) | (7<<12));  // Sampling time of 3 cycles for channel 1 and channel 4

//6. Set the Regular channel sequence length in ADC_SQR1
	ADC1->SQR1 |= (2<<20);   // SQR1_L =2 for 3 conversions
	
//7. Set the Respective GPIO PINs in the Analog Mode	
	GPIOA->MODER |= (3<<2);  // analog mode for PA 1
	GPIOA->MODER |= (3<<8);  // analog mode for PA 4
	
	
	ADC1->SMPR1 |= (7<<24); //sampling time 21
	
	ADC->CCR |= (1<<23) // TEMPERATURE SENSOR
	
	
	/***********************/
	// Enable DMA for ADC
	ADC1->CR2 |= (1<<8);
	
	// Enable coutiue using DMA 
	ADC1->CR2 |= (1<<9);
	
	// Channel Sequence
	ADC1->SQR3 |= (1<<0);  // SEQ1 for Channel 1
	ADC1->SQR3 |= (4<<5);  // SEQ2 for CHannel 4
	ADC1->SQR3 |= (18<<10);  // SEQ2 for CHannel 18
	
}

void ADC_Enable (void)
{
	
	
	ADC1->CR2 |= 1<<0;   // ADON =1 enable ADC1
	
	uint32_t delay = 10000;
	while (delay--);
}

void ADC_Start (void)
{
	ADC1->SR = 0;        // clear the status register
	
	ADC1->CR2 |= (1<<30);  // start the conversion
}


void DMA_Init (void)
{

	RCC->AHB1ENR |= (1<<22);  // DMA2EN = 1

	DMA2_Stream4->CR &= ~(3<<6);  // Peripheral to memory

	DMA2_Stream4->CR |= (1<<8);  // CIRC = 1

	DMA2_Stream4->CR |= (1<<10);  // MINC = 1; Enable Memory Address Increment

	DMA2_Stream4->CR |= (1<<11)|(1<<13);  // Set the size for data , 16 bit data

	DMA2_Stream4->CR |= (4<<25);  // Channel 4 selected
}

void DMA_Config (uint32_t srcAdd, uint32_t destAdd, uint16_t size)
{

	DMA2_Stream4->NDTR = size;   // Set the size of the transfer
	
	DMA2_Stream4->PAR = srcAdd;  // Source address is peripheral address
	
	DMA2_Stream4->M0AR = destAdd;  // Destination Address is memory address

	DMA2_Stream4->CR |= (1<<0);  // EN =1
}

uint16_t RxData[12];

int main() {
	
	SysClockConfig ();
	
	ADC_Init ();
	ADC_Enable ();
	DMA_Init ();
	
	DMA_Config ((uint32_t ) &ADC1->DR, (uint32_t) RxData, 3);
	
	ADC_Start ();

while(1) {

}


}