#include "stm32f4xx.h"
#include "RccConfig.h"

void GPIO_Config () {

	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

	GPIOA->MODER |= (2 << GPIO_MODER_MODE8_Pos); // AF mode

  GPIOA->AFR[1] |= (1 << GPIO_AFRH_AFSEL8_Pos); // AF1 = TIM1
}

void TIM1_Config () {

	RCC->APB2ENR |= RCC_APB2ENR_TIM1EN; // en clock

	TIM1->CCMR1 |= TIM_CCMR1_OC1PE; //  CCR1 preload register. preload value will be in queue and will not be taken in account immediately
	TIM1->CR1 |= TIM_CR1_ARPE; // the auto-reload preload register ENABLE

	TIM1->CCMR1 |= (6 << TIM_CCMR1_OC1M_Pos); // ‘110’ (PWM mode 1)

	TIM1->EGR |= TIM_EGR_UG; // As the preload registers are transferred to the shadow registers the user must initialize all the registers by setting the UG bit in the TIMx_EGR register.


	TIM1->ARR = 0xffff - 1;
	TIM1->PSC = 72 - 1;

	//TIM1->CR1 |= (1 << TIM_CR1_DIR_Pos); // IF 1: Counter used as downcounter

	//TIM1->DIER |= (1 << TIM_DIER_CC1IE_Pos);

	//TIM1->CCR1 = 50;

	TIM1->DIER |= TIM_DIER_UDE; // Update DMA request enable

	TIM1->DIER |= TIM_DIER_CC1DE;//  Capture/Compare 1 DMA request enable

	TIM1->CR1 |= TIM_CR1_CEN; // en timer

	while (!(TIM1->SR & TIM_SR_UIF)); // wait for flag to set
}
void DMA_Config (uint8_t *address) {

	RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN;

	DMA1_Stream6->CR &= ~DMA_SxCR_CHSEL; // channel 0

	DMA1_Stream6->CR |= (1 << DMA_SxCR_MSIZE_Pos); // 16-bit memory size

	DMA1_Stream6->CR |= (1 << DMA_SxCR_PSIZE_Pos); // 16-bit peripheral size

	DMA1_Stream6->NDTR = 2;

	DMA1_Stream6->PAR = (uint32_t)&TIM1->CCR1;

	DMA1_Stream6->M0AR = (uint32_t)address;

	DMA1_Stream6->CR |= (1 << DMA_SxCR_DIR_Pos) // Data transfer direction

}

uint16_t pwmArr[2];

int main ()  {

	SysClockConfig ();

	pwmArr[0] = 10;
  pwmArr[1] = 30;

	GPIO_Config ();
	DMA_Config ((uint8_t*)pwmArr);
	TIM1_Config ();

	DMA1_Stream6->CR |= DMA_SxCR_EN;

while (1) {



}


}
