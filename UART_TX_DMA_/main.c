
#include "RccConfig.h"
#include "stm32f4xx.h"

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
uint8_t data[10240];

int indx = 49; // char 1

void USART2_Config () {
	
	RCC->APB1ENR |= (1 << RCC_APB1ENR_USART2EN_Pos);
	
	USART2->BRR = SystemCoreClock / 115200; // baud rate
	
	//USART2->CR1 |= (1 << USART_CR1_TXEIE_Pos); // Transmit Data Register Empty Interrupt Enable
	
	//USART2->CR1 |= (1 << USART_CR1_TCIE_Pos); // Transmission complete interrupt enable
	
	//USART2->CR1 |= (1 << USART_CR1_RXNEIE_Pos); // Receive Data Register Not Empty Interrupt Enable
	
	USART2->CR1 |= (1 << USART_CR1_TE_Pos); // transmitter en
	
	//USART2->CR1 |= (1 << USART_CR1_RE_Pos); // receiver en
	
	USART2->CR3 |= (1 <<USART_CR3_DMAT_Pos); // : DMA enable transmitter
	
	// USART2->CR3 |= (1 << USART_CR3_DMAR_Pos); // DMA enable receiver
	
	USART2->CR1 |= (1 << USART_CR1_UE_Pos); // EN USART

}



/*void USART_Send_Byte (uint8_t byte) {

	while (!(USART2->SR & USART_SR_TXE));
	USART2->DR = byte;
}
void USART_Send_String (char *str) {

    while (*str) {
        USART_Send_Byte(*str++);
    }

}*/

void GPIO_Config () {
	
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

	GPIOA->MODER |= (2 << GPIO_MODER_MODE2_Pos); // AF mode for PA2 (TX)
	
	GPIOA->MODER |= (2 << GPIO_MODER_MODE3_Pos); // AF mode for PA3 (RX)

  GPIOA->AFR[0] |= (7 << GPIO_AFRL_AFSEL2_Pos); // AF7 = USART2
	
	GPIOA->AFR[0] |= (7 << GPIO_AFRL_AFSEL3_Pos); // AF7 = USART2
	
	GPIOA->OSPEEDR |= (3 << GPIO_OSPEEDR_OSPEED2_Pos) | (3 << GPIO_OSPEEDR_OSPEED3_Pos);

}

void DMA_Config (uint8_t *address) {

	RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN;
	
	DMA1_Stream6->CR |= (4 << DMA_SxCR_CHSEL_Pos); // channel 4
	
	//DMA1_Stream6->CR |= (1 << DMA_SxCR_MSIZE_Pos); // 16-bit memory size 
	
	//DMA1_Stream6->CR |= (1 << DMA_SxCR_PSIZE_Pos); // 16-bit peripheral size 
	
	DMA1_Stream6->CR |= (1 << DMA_SxCR_TCIE_Pos); // Transfer complete interrupt enable (FOR TX AND RX)
	
	DMA1_Stream6->CR |= (1 << DMA_SxCR_HTIE_Pos); // Half transfer interrupt enable (FOR TX AND RX)
	
	DMA1_Stream6->CR |= (1 << DMA_SxCR_MINC_Pos); // Memory increment mode
	
	//DMA1_Stream6->CR |= (1 << DMA_SxCR_CIRC_Pos); // Circular mode
	
	NVIC_EnableIRQ(DMA1_Stream6_IRQn);
	
	DMA1_Stream6->CR |= (1 << DMA_SxCR_PL_Pos); //  Priority level

  /* 00: Low, 01: Medium, 10: High, 11: Very high */
	
	DMA1_Stream6->CR |= (1 << DMA_SxCR_DIR_Pos); // Data transfer direction
	
	/* 00: Peripheral-to-memory, 01: Memory-to-peripheral, 10: Memory-to-memory*/ 
	
	DMA1_Stream6->NDTR = 4; // Number of data items to transfer
	
	DMA1_Stream6->PAR = (uint32_t)&USART2->DR; // Peripheral address

	DMA1_Stream6->M0AR = (uint32_t)address; // Memory address
	
	//DMA1_Stream4->CR |= DMA_SxCR_EN;
	
}

void DMA1_Stream6_IRQHandler(void) {
   if (DMA1->HISR & DMA_HISR_TCIF6) // Transfer complete
	 {
      DMA1->HIFCR = DMA_HIFCR_CTCIF6; 
			for (uint32_t i = 0; i < 10240; i++)
			{
				data[i] = indx;
			}
			indx++;
      if (indx>=60)
			{
				DMA1_Stream6->CR &= ~DMA_SxCR_EN;
			}				
    }
	 
		if (DMA1->HISR & DMA_HISR_HTIF6)// Half complete
    {
      DMA1->HIFCR = DMA_HIFCR_CHTIF6; 
			for (uint32_t i = 0; i < 5120; i++)
			{
				data[i] = indx;
			}
			indx++;    
    }
}

int main () {
	
	SysClockConfig ();
	GPIO_Config();
	USART2_Config();
	DMA_Config((uint8_t*)data);
	
	DMA1_Stream6->CR |= DMA_SxCR_EN;
	
	
	//USART_Send_String(data);
	
while (1) {





}



}