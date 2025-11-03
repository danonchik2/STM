
// USART FLAGS IN USARTx->SR
/* 
USART_SR_TXE - Transmit data register empty
USART_SR_TC - Transmission complete
USART_SR_RXNE - Read data register not empty
*/

// DMA FLAGS 
/* 
DMA_HISR_TCIF - Stream x transfer complete interrupt flag
DMA_HISR_HTIF - Stream x half transfer interrupt flag
*/

#include "RccConfig.h"
#include "stm32f4xx.h"

#include <stdio.h>
#include "string.h"

uint8_t data[256];
uint8_t FinalData[4096];

int HTC = 0;
int FTC = 0;
uint32_t indx = 0;
int size_of_rx = 0;
uint32_t size = 0;

int index = 0;

void USART2_Config () {
	
	RCC->APB1ENR |= (1 << RCC_APB1ENR_USART2EN_Pos);
	
	USART2->BRR = SystemCoreClock / 115200; // baud rate
	
	USART2->CR1 |= (1 << USART_CR1_RE_Pos); // receiver en
	
	USART2->CR3 |= (1 << USART_CR3_DMAR_Pos); // DMA enable receiver
	
	USART2->CR1 |= (1 << USART_CR1_UE_Pos); // EN USART

}

void DMA_Config (uint8_t *address) {

	RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN;
	
	DMA1_Stream6->CR |= (4 << DMA_SxCR_CHSEL_Pos); // channel 4
	
	DMA1_Stream6->CR |= (1 << DMA_SxCR_MINC_Pos); // Memory increment mode
	
	DMA1_Stream6->CR |= (1 << DMA_SxCR_TCIE_Pos); // Transfer complete interrupt enable (FOR TX AND RX)
	
	DMA1_Stream6->CR |= (1 << DMA_SxCR_HTIE_Pos); // Half transfer interrupt enable (FOR TX AND RX)
	
	DMA1_Stream6->CR |= (1 << DMA_SxCR_CIRC_Pos);
	
	NVIC_EnableIRQ(DMA1_Stream6_IRQn);
	
	DMA1_Stream6->CR |= (1 << DMA_SxCR_PL_Pos); //  Priority level
	
	DMA1_Stream6->CR &= ~(3 << DMA_SxCR_DIR_Pos); // Data transfer direction
	
	DMA1_Stream5->NDTR = 20; 
	
	DMA1_Stream6->PAR = (uint32_t)&USART2->DR; // Peripheral address

	DMA1_Stream6->M0AR = (uint32_t)address; // Memory address
	
	DMA1_Stream5->CR |= DMA_SxCR_EN;
	
}

void DMA1_Stream6_IRQHandler(void) {
    
	if (DMA1->HISR & DMA_HISR_TCIF5) 
		{
        DMA1->HIFCR = DMA_HIFCR_CTCIF5;
				memcpy (FinalData+indx, data+128, 128);
				memset(data+128, '\0', 128);
				indx += 128;
				HTC=0;
				FTC=1;

    }
		
	if (DMA1->HISR & DMA_HISR_HTIF5) 
		{
        DMA1->HIFCR = DMA_HIFCR_CHTIF5; 
				if (size_of_rx == 0)
				{
					size = ((data[0]-48)*1000) + ((data[1]-48)*100) + ((data[2]-48)*10) + ((data[3]-48));
					indx =0;
					memcpy(FinalData+indx, data+4, 124);
					memset (data, '\0', 128);
					indx += 124;
					size_of_rx = 1;
				}

				else
				{
					memcpy (FinalData+indx, data, 128);
					memset(data, '\0', 128);
					indx += 128;
				}

				HTC=1;
				FTC=0;
    }
}

void GPIO_Config () {
// config yourself its dull

}

int main () {
	
	SysClockConfig ();
	GPIO_Config();
	USART2_Config();
	
	DMA1_Stream6->CR |= DMA_SxCR_EN;
	
while (1) {
	// isnot finished
	 if (((size-indx)>0) && ((size-indx)<128))
	  
		  if (HTC == 1)
		  {
			  
		  }

		  else if (FTC==1)
		  {
			  
		  }
	  }

	  else if ((indx == size) && ((HTC==1) || (FTC==1)))
	  {
		  
	  }
}

}