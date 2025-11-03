#include "stm32f4xx.h"  
#include "RccConfig.h"

volatile uint32_t ICValue = 0;
volatile uint32_t Frequency = 0;
volatile float    Duty = 0.0f;

void GPIO_Config () {
	
	/* PA8: PWM OUTPUT*/
    GPIOA->MODER   = (GPIOA->MODER & ~(3u << (8*2))) | (2u << (8*2));
    GPIOA->OTYPER &= ~(1u << 8);
    GPIOA->OSPEEDR = (GPIOA->OSPEEDR & ~(3u << (8*2))) | (3u << (8*2));
    GPIOA->PUPDR   = (GPIOA->PUPDR & ~(3u << (8*2))) | (0u << (8*2));
    GPIOA->AFR[1]  = (GPIOA->AFR[1] & ~(0xFu << ((8-8)*4))) | (1u << ((8-8)*4)); /* AFRH, PA8 -> AF1 */

    /* PA0: AF1, same config */
    GPIOA->MODER   = (GPIOA->MODER & ~(3u << (0*2))) | (2u << (0*2));
    GPIOA->OTYPER &= ~(1u << 0);
    GPIOA->OSPEEDR = (GPIOA->OSPEEDR & ~(3u << (0*2))) | (3u << (0*2));
    GPIOA->PUPDR   = (GPIOA->PUPDR & ~(3u << (0*2))) | (0u << (0*2));
    GPIOA->AFR[0]  = (GPIOA->AFR[0] & ~(0xFu << (0*4))) | (1u << (0*4)); /* AFRL, PA0 -> AF1 */

    /* PA1: AF1 */
    GPIOA->MODER   = (GPIOA->MODER & ~(3u << (1*2))) | (2u << (1*2));
    GPIOA->OTYPER &= ~(1u << 1);
    GPIOA->OSPEEDR = (GPIOA->OSPEEDR & ~(3u << (1*2))) | (3u << (1*2));
    GPIOA->PUPDR   = (GPIOA->PUPDR & ~(3u << (1*2))) | (0u << (1*2));
    GPIOA->AFR[0]  = (GPIOA->AFR[0] & ~(0xFu << (1*4))) | (1u << (1*4)); /* AFRL, PA1 -> AF1 */
}
	
void TIM1_Config () {

	RCC->APB2ENR |= RCC_APB2ENR_TIM1EN; // en clock
	
	TIM1->CCMR1 |= TIM_CCMR1_OC1PE; //  preload register must be enabled
	TIM1->CR1 |= TIM_CR1_ARPE; // the auto-reload preload register ENABLE
	
	TIM1->CCMR1 |= (6 << TIM_CCMR1_OC1M_Pos); // ‘110’ (PWM mode 1)
	//TIM1->CCER |= TIM_CCER_CC1E;// polarity
	
	TIM1->EGR |= TIM_EGR_UG; // As the preload registers are transferred to the shadow registers the user must initialize all the registers by setting the UG bit in the TIMx_EGR register.
	
	TIM1->ARR = 0xffff - 1;
	TIM1->PSC = 72 - 1;
	
	TIM1->CCR1 = 50;
	
	//TIM1->DIER |= TIM_DIER_UDE; // Update DMA request enable
	
	//TIM1->DIER |= TIM_DIER_CC1DE;//  Capture/Compare 1 DMA request enable
	
	TIM1->CR1 |= TIM_CR1_CEN; // en timer
	
	while (!(TIM1->SR & TIM_SR_UIF)); // wait for flag to set
}

void TIM2_Config () {

	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN; // en clock
	
	TIM2->CCMR1 |=  (1 << TIM_CCMR1_CC1S_Pos) | (3u << TIM_CCMR1_IC1PSC_Pos); /* CC1S=01, IC1PSC=11 => DIV8 
	01: CC1 channel is configured as input, IC1 is mapped on TI1 */
	
  TIM2->CCMR1 |=  (2u << TIM_CCMR1_CC2S_Pos); /* CC2S=10 => Indirect TI1 */
	
	TIM1->EGR |= TIM_EGR_UG; // As the preload registers are transferred to the shadow registers the user must initialize all the registers by setting the UG bit in the TIMx_EGR register.
	
  TIM2->DIER |= TIM_DIER_CC1IE; /* Enable channel 1 interrupt */
	TIM2->EGR |= TIM_EGR_UG;  // update registers
	
	NVIC_EnableIRQ(TIM2_IRQn);
	
	TIM1->CR1 |= TIM_CR1_CEN; // en timer
	
	while (!(TIM2->SR & TIM_SR_UIF)); // wait for flag to set
}

void TIM2_IRQHandler(void) {
    if (TIM2->SR & TIM_SR_CC1IF) {
        /* Read captured period on CH1 and duty on CH2 */
        uint32_t ccr1 = TIM2->CCR1; /* period */
        uint32_t ccr2 = TIM2->CCR2; /* high time (with indirect+falling) */

        ICValue = ccr1;

        if (ICValue != 0u) {
            Duty = ( (float)ccr2 * 100.0f ) / (float)ccr1;
            Frequency = 90000000u / ccr1;
        }

        TIM2->SR &= ~TIM_SR_CC1IF;
    }
}

int main ()  {

	SysClockConfig ();
	
	GPIO_Config ();
	TIM1_Config ();
	TIM2_Config ();

while (1) {



}


}