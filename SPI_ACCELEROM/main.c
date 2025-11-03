#include "RccConfig.h"
#include "stm32f4xx.h"
#include <stdio.h>

void SPI_Config() {
		RCC->APB2ENR |= (1 << RCC_APB2ENR_SPI1EN_Pos);   
	
		SPI1->CR1 &= ~(7 << SPI_CR1_BR_Pos); 
		SPI1->CR1 |= (2 << SPI_CR1_BR_Pos); // Baud rate control !!!
		//SPI1->CR1 |= (1 << SPI_CR1_CPHA_Pos); // Clock phase
		//SPI1->CR1 |= (1 << SPI_CR1_CPOL_Pos); // Clock polarity 
		//SPI1->CR1 &= ~(1 << SPI_CR1_LSBFIRST_Pos);  // Least Significant Bit 
	
		SPI1->CR1 |= (1 << SPI_CR1_SSM_Pos); // SSM: Software slave management
		SPI1->CR1 |= (1 << SPI_CR1_SSI_Pos); //Internal slave select
		SPI1->CR1 |= (1 << SPI_CR1_MSTR_Pos); // Master selection
		SPI1->CR1 |= (1 << SPI_CR1_SPE_Pos); // enable
	
}

void GPIO_Config() {
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN; 
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	
	GPIOB->MODER |= (2<<12);   // PB6 as AF for USART1_TX
  GPIOA->MODER |=  (1 << 8); // output PA4 for SPI Slave select

  GPIOA->MODER |= (2 << GPIO_MODER_MODE5_Pos) | (2 << GPIO_MODER_MODE6_Pos) | (2 << GPIO_MODER_MODE7_Pos);// PA5, PA6, PA7 as AF for SPI SPI1_SCK, SPI1_MISO, SPI1_MOSI
  
  GPIOB->AFR[0] |= (7 << 24); // AF7
  GPIOA->AFR[0] |= (5 << 20) | (5 << 24) | (5 << 28); // AF5 for SPI1
	
	GPIOB->OSPEEDR |= (2<<12);

  GPIOA->OSPEEDR |= (2 << 10) | (2 << 12) | (2 << 14);
}

void UART_Config() {
	
	RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
	
	USART1->BRR = SystemCoreClock / 115200; 
	
	USART1->CR1 |= (1 << USART_CR1_TE_Pos);
	USART1->CR1 |= (1<< USART_CR1_RE_Pos);

}
void SPI_TX(uint8_t address , uint8_t data){
	  GPIOA->BSRR = (1 << 20);  // low

    while (!(SPI1->SR & SPI_SR_TXE));
    *(volatile uint8_t *)&SPI1->DR = address;

    while (!(SPI1->SR & SPI_SR_TXE));
    *(volatile uint8_t *)&SPI1->DR = data;

    while (SPI1->SR & SPI_SR_BSY);
    GPIOA->BSRR = (1 << 4);  // high

}
uint8_t SPI_RX(uint8_t address){
	
	GPIOA->BSRR = (1 << 20);  // low
    while (!(SPI1->SR & SPI_SR_TXE));
    *(volatile uint8_t *)&SPI1->DR = address | 0x80; 
	
	    while (!(SPI1->SR & SPI_SR_RXNE));
    volatile uint8_t dummy = *(volatile uint8_t *)&SPI1->DR;

    while (!(SPI1->SR & SPI_SR_TXE));
    *(volatile uint8_t *)&SPI1->DR = 0x00; // send dummy

    while (!(SPI1->SR & SPI_SR_RXNE));
    uint8_t data = *(volatile uint8_t *)&SPI1->DR;

    GPIOA->BSRR = (1 << 4); // high
    return data;
}


void UART_SendByte(uint8_t byte) {
    while (!(USART1->SR & USART_SR_TXE));
    USART1->DR = (uint16_t)byte;
}

void UART_SendBytes(uint8_t* data, uint8_t len) {
    for (uint8_t i = 0; i < len; i++) {
        UART_SendByte(data[i]);
    }
}

void LIS3DSH_Init(void) {
    //  WHO_AM_I (0x0F) — 0x3F
    uint8_t whoami = SPI_RX(0x0F);
    if (whoami != 0x3F) {

    }

    // CTRL_REG4 (0x20) —  ON
    SPI_TX(0x20, 0x67);

    // CTRL_REG5 (0x24)
    SPI_TX(0x24, 0x88);

    // CTRL_REG6 (0x25) — FIFO
    SPI_TX(0x25, 0x00);
}


int main () {
	SysClockConfig();
	GPIO_Config();
	SPI_Config ();
	UART_Config();
	USART1->CR1 |= (1<<13); // USART1 en
	
	LIS3DSH_Init();

	
	 char buffer[6];
	
	while (1){
				uint8_t xl = SPI_RX(0x28);
				uint8_t xh = SPI_RX(0x29);
				uint8_t yl = SPI_RX(0x2A);
				uint8_t yh = SPI_RX(0x2B);
				uint8_t zl = SPI_RX(0x2C);
				uint8_t zh = SPI_RX(0x2D);

     /*   int16_t x = (int16_t)(xh << 8) | xl;
        int16_t y = (int16_t)(yh << 8) | yl;
        int16_t z = (int16_t)(zh << 8) | zl;
		*/
buffer[0] = xl;
buffer[1] = xh;
UART_SendBytes((uint8_t*)buffer, 2);
        
        for (volatile int i = 0; i < 100000; i++);
}
}