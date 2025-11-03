
#include "RccConfig.h"
#include "stm32f4xx.h"

void GPIO_Config() {
	
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

	RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
	
	GPIOB->MODER |= (2 << GPIO_MODER_MODE8_Pos) | (2 << GPIO_MODER_MODE9_Pos); // af for pin 8, 9

	GPIOB->OTYPER |= (1 << GPIO_OTYPER_OT8_Pos) | (1 << GPIO_OTYPER_OT9_Pos); //  open drain 

	GPIOB->OSPEEDR |= (3 << GPIO_OSPEEDR_OSPEED8_Pos) | (3 << GPIO_OSPEEDR_OSPEED9_Pos); //very hight speed
	
	GPIOB->PUPDR |= (1 << GPIO_PUPDR_PUPD8_Pos) | (1 << GPIO_PUPDR_PUPD9_Pos); //PULL UP
	
	GPIOB->AFR[1] |= (4 << GPIO_AFRH_AFSEL8_Pos) | (4 << GPIO_AFRH_AFSEL9_Pos); //AF 4
}
	
void I2C_Config() {

	I2C1->CR1 |= (1 << I2C_CR1_SWRST_Pos); //reser
	
	I2C1->CR1 &= ~(1 << I2C_CR1_SWRST_Pos); // clear reset
	
	I2C1->CR2 |= (42 << I2C_CR2_FREQ_Pos); // FREQUENCY
	
	I2C1->CCR |= 225 << 0;
	
	I2C1->TRISE = 48;
	
	I2C1->CR1 |= (1 << I2C_CR1_PE_Pos); // peripheral enable
}

void I2C_Start() {

	I2C1->CR1 |= (1 << I2C_CR1_START_Pos); //  Start generation
	while (!(I2C1->SR1 & I2C_SR1_SB));
}

void I2C_Transfer(uint8_t data) {

	while (!(I2C1->SR1 & I2C_SR1_TXE)){}; // TxE: Data register empty (transmitters) shift register empty
	I2C1->DR = data;
	while (!(I2C1->SR1 & I2C_SR1_BTF)){}; // Byte transfer finished
}

void I2C_Address_Transfer (uint8_t address) 
{
	
	I2C1->DR = address;
	while (!(I2C1->SR1 & I2C_SR1_ADDR)){}; // Address sent (master mode)/matched (slave mode)
	uint8_t temp = I2C1->SR1 | I2C1->SR2;// to clear ADDR bit
}

void I2C_Stop() {

		I2C1->CR1 |= (1 << I2C_CR1_STOP_Pos);
}

void I2C_WriteMulti(uint8_t *data, uint8_t size) {
	while (!(I2C1->SR1 & I2C_SR1_TXE)){}; // TxE: Data register empty (transmitters) shift register empty
	while(size){
	while (!(I2C1->SR1 & I2C_SR1_TXE)){};
	I2C1->DR = (volatile uint32_t)*data++;
	size--;
	}
}
	
	
int main () {
	
	SysClockConfig();
	GPIO_Config();

while (1) {
}
}