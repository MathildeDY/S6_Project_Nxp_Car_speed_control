/*
 * bsp.c
 *
 *  Created on: Apr 2, 2025
 *      Author: mathilde.dyla
 */

#include "bsp.h"

/*
 * Input Capture timer init (version periode)
 */
//void Encodeur_Init ()
//{
//	// Enable GPIOB clock
//	RCC->AHBENR |= RCC_AHBENR_GPIOBEN;
//
//	// Configure PB4 as Alternate function
//	GPIOB->MODER &= ~(GPIO_MODER_MODER4_Msk);
//	GPIOB->MODER |=  (0x02 <<GPIO_MODER_MODER4_Pos);
//
//	// Set PB4 to AF1 (TIM3_CH1)
//	GPIOB->AFR[0] &= ~(0x000F0000);
//	GPIOB->AFR[0] |=  (0x00010000);
//
//	// Enable TIM3 clock
//	RCC -> APB1ENR |= RCC_APB1ENR_TIM3EN;
//
//	// Reset TIM3 configuration
//	TIM3->CR1  = 0x0000;
//	TIM3->CR2  = 0x0000;
//	TIM3->CCER = 0x0000;
//
//	// Set TIM3 prescaler
//	// Fck = 48MHz -> /1 = 48MHz counting frequency
//	TIM3->PSC = (uint16_t) 1 -1;
//
//	// Set Auto-Reload to maximum value
//	TIM3->ARR = (uint16_t) 0xFFFF;
//
//	// Setup Input Capture
//	TIM3->CCMR1 = 0x0000;
//	TIM3->CCMR2 = 0x0000;
//
//	// Channel 1 input on TI2
//	TIM3->CCMR1 |= (0x01 <<TIM_CCMR1_CC1S_Pos);
//
//	// Channel 2 input also on TI1
//	TIM3->CCMR1 |= (0x02 <<TIM_CCMR1_CC2S_Pos);
//
//	// Filter both channels with N=4
//	TIM3->CCMR1 |= (0x02 <<TIM_CCMR1_IC1F_Pos) | (0x02 <<TIM_CCMR1_IC2F_Pos);
//
//	// Select rising edge for channel 1
//	TIM3->CCER |= (0x00 <<TIM_CCER_CC1NP_Pos) | (0x00 <<TIM_CCER_CC1P_Pos);
//
//	// Select falling edge for channel 2
//	TIM3->CCER |= (0x00 <<TIM_CCER_CC2NP_Pos) | (0x01 <<TIM_CCER_CC2P_Pos);
//
//	// Enable capture on channel 1 & channel 2
//	TIM3->CCER |= (0x01 <<TIM_CCER_CC1E_Pos) | (0x01 <<TIM_CCER_CC2E_Pos);
//
//	// Choose Channel 1 as trigger input
//	TIM3->SMCR |= (0x05 <<TIM_SMCR_TS_Pos);
//
//	// Slave mode -> Resets counter when trigger occurs
//	TIM3->SMCR |= (0x4 <<TIM_SMCR_SMS_Pos);
//
//	// Enable TIM3
//	TIM3->CR1 |= TIM_CR1_CEN;
//}

void Encoder_Init_freq() { // Version frequence

	/*
	 *  TIM6 count down 5ms (cameras update delay)
	 */
	// Enable TIM6 clock
	RCC->APB1ENR |= RCC_APB1ENR_TIM6EN;

	// Reset TIM6 configuration
	TIM6->CR1 = 0x0000;
	TIM6->CR2 = 0x0000;

	// Set TIM6 prescaler
	// Fck = 48MHz -> /48000 = 1kHz counting frequency
	TIM6->PSC = (uint16_t) 48000 -1;

	// Set TIM6 auto-reload register for 5ms
	TIM6->ARR = (uint16_t) 5 -1;

	// Enable auto-reload preload
	TIM6->CR1 |= TIM_CR1_ARPE;

	// Enable Interrupt upon Update Event
	TIM6->DIER |= TIM_DIER_UIE;

	// Start TIM6 counter
	TIM6->CR1 |= TIM_CR1_CEN;

	/*
	 * TIM 3 counts the rising edges while TIM 6 counts
	 */

	// The encoder output must be connected to PA6

	// Enable GPIOB Clock
	RCC->AHBENR |= RCC_AHBENR_GPIOBEN;

	// Configure PB5 as Alternate function
	GPIOB->MODER &= ~(GPIO_MODER_MODER5_Msk);
	GPIOB->MODER |=  (0x02 <<GPIO_MODER_MODER5_Pos);

	// Set PB5 to AF1 (TIM3_CH2)
	GPIOB->AFR[0] &= ~(0x00F00000);
	GPIOB->AFR[0] |=  (0x00100000);

	// Enable TIM3 Clock
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

	// Reset TIM3 configuration
	TIM3->CR1  = 0x0000;
	TIM3->CCER = 0x0000;

	// Reset Input Capture configuration
	TIM3->CCMR1 = 0x0000;

	// Configure channel 2 to detect rising edge on TI2
	TIM3->CCMR1 |= (0x01 << TIM_CCMR1_CC2S_Pos);

	// Rising edge
	TIM3->CCER |= (0x00 << TIM_CCER_CC2P_Pos) | (0x00 << TIM_CCER_CC2NP_Pos);

	// External clock mode 1
	TIM3->SMCR |= (0x07 << TIM_SMCR_SMS_Pos);

	// TI2 source de clock
	TIM3->SMCR &= ~(TIM_SMCR_TS_Msk);
	TIM3->SMCR |= (0x06 << TIM_SMCR_TS_Pos);

	// Initialisation
	TIM3->CNT = 0;

	// Enable TIM3
	TIM3->CR1 |= TIM_CR1_CEN;

}

void BSP_NVIC_Init()
{
	// Set priority level 1 for TIM6 interrupt
	NVIC_SetPriority(TIM6_DAC_IRQn, 1);

	// Enable TIM6 interrupts
	NVIC_EnableIRQ(TIM6_DAC_IRQn);
}

/*
 * BSP_Console_Init()
 * USART2 @ 115200 Full Duplex
 * 1 start - 8-bit - 1 stop
 * TX -> PA2 (AF1)
 * RX -> PA3 (AF1)
 */

void BSP_Console_Init()
{
	// Enable GPIOA clock
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

	// Configure PA2 and PA3 as Alternate function
	GPIOA->MODER &= ~(GPIO_MODER_MODER2_Msk | GPIO_MODER_MODER3_Msk);
	GPIOA->MODER |= (0x02 <<GPIO_MODER_MODER2_Pos) | (0x02 <<GPIO_MODER_MODER3_Pos);

	// Set PA2 and PA3 to AF1 (USART2)
	GPIOA->AFR[0] &= ~(0x0000FF00);
	GPIOA->AFR[0] |=  (0x00001100);

	// Enable USART2 clock
	RCC -> APB1ENR |= RCC_APB1ENR_USART2EN;

	// Clear USART2 configuration (reset state)
	// 8-bit, 1 start, 1 stop, CTS/RTS disabled
	USART2->CR1 = 0x00000000;
	USART2->CR2 = 0x00000000;
	USART2->CR3 = 0x00000000;

	// Select PCLK (APB1) as clock source
	// PCLK -> 48 MHz
	RCC->CFGR3 &= ~RCC_CFGR3_USART2SW_Msk;

	// Baud Rate = 115200
	// With OVER8=0 and Fck=48MHz, USARTDIV =   48E6/115200 = 416.6666
	// BRR = 417 -> Baud Rate = 115107.9137 -> 0.08% error
	//
	// With OVER8=1 and Fck=48MHz, USARTDIV = 2*48E6/115200 = 833.3333
	// BRR = 833 -> Baud Rate = 115246.0984 -> 0.04% error (better)
	USART2->CR1 |= USART_CR1_OVER8;
	USART2->BRR = 833;

	// Enable both Transmitter and Receiver
	USART2->CR1 |= USART_CR1_TE | USART_CR1_RE;

	// Enable USART2
	USART2->CR1 |= USART_CR1_UE;
}

/*
 * ADC_Init()
 * Initialize ADC for a single channel conversion
 * on channel 4 -> pin PA4
 */

void BSP_ADC_Init()
{
	// Enable GPIOA clock
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

	// Configure pin PA4 as analog
	GPIOA->MODER &= ~GPIO_MODER_MODER4_Msk;
	GPIOA->MODER |= (0x03 <<GPIO_MODER_MODER4_Pos);

	// Enable ADC clock
	RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

	// Reset ADC configuration
	ADC1->CR 	= 0x00000000;
	ADC1->CFGR1  = 0x00000000;
	ADC1->CFGR2  = 0x00000000;
	ADC1->CHSELR = 0x00000000;

	// Enable continuous conversion mode
	ADC1->CFGR1 |= ADC_CFGR1_CONT;

	// 12-bit resolution
	ADC1->CFGR1 |= (0x00 <<ADC_CFGR1_RES_Pos);

	// Select PCLK/2 as ADC clock
	ADC1->CFGR2 |= (0x01 <<ADC_CFGR2_CKMODE_Pos);

	// Set sampling time to 28.5 ADC clock cycles
	ADC1->SMPR = 0x03;

	// Select channel 4
	ADC1->CHSELR |= ADC_CHSELR_CHSEL4;


	// Enable ADC
	ADC1->CR |= ADC_CR_ADEN;

	// Start conversion
	ADC1->CR |= ADC_CR_ADSTART;
}

/*
 * BSP_TIMER_PWM_Init()
 * TIM1 as Output Compare PWM mode
 * Channel 1 -> PA8 (AF2)
 * Channel 2 -> PA9 (AF2)
 */

void BSP_TIMER_PWM_Init() {

	// Enable GPIOA clock
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

	// Configure PA8 and PA9 as Alternate Function
	GPIOA->MODER &= ~(GPIO_MODER_MODER8_Msk | GPIO_MODER_MODER9_Msk);
	GPIOA->MODER |=  (0x02 <<GPIO_MODER_MODER8_Pos) | (0x02 <<GPIO_MODER_MODER9_Pos);

	// Set PA8 and PA9 to AF2 (TIM1)
	GPIOA->AFR[1] &= ~(0x000000FF);
	GPIOA->AFR[1] |=  (0x00000022);

	// Enable TIM1 clock
	RCC -> APB2ENR |= RCC_APB2ENR_TIM1EN;

	// Reset TIM1 configuration
	TIM1->CR1  = 0x0000;
	TIM1->CR2  = 0x0000;
	TIM1->CCER = 0x0000;

	// Set TIM1 prescaler
	// Fck = 48MHz -> /48 = 1MHz counting frequency (1µs resolution)
	TIM1->PSC = (uint16_t) 48 -1;

	// Set Auto-Reload to period = 11ms
	TIM1->ARR = (uint16_t) 11000;

	// Enable Auto-Reload Preload register
	TIM1->CR1 |= TIM_CR1_ARPE;

	// Setup Input Capture
	TIM1->CCMR1 = 0x0000;
	TIM1->CCMR2 = 0x0000;

	// Setup PWM mode 1 output
	TIM1->CCMR1 |= (0x06 <<TIM_CCMR1_OC1M_Pos) | TIM_CCMR1_OC1PE;
	TIM1->CCMR1 |= (0x06 <<TIM_CCMR1_OC2M_Pos) | TIM_CCMR1_OC2PE;

	// Set default PWM values
	TIM1->CCR1 = 1480;
	TIM1->CCR2 = 1480;

	// Enable Outputs
	TIM1->CCER |= TIM_CCER_CC1E | TIM_CCER_CC2E;

	// Enable Main output
	TIM1->BDTR |= TIM_BDTR_MOE;

	// Enable TIM1
	TIM1->CR1 |= TIM_CR1_CEN;
}

void BSP_DELAY_ms(uint32_t delay)
{
	uint32_t	i;
	for(i=0; i<(delay*2500); i++);		// Tuned for ms at 48MHz
}

void MOTOR_Cmd_Update (int16_t cmd) {

	// Clamp command
	if (cmd >  1700) cmd =  1700;
	if (cmd < 1505) cmd = 1490;

	// Apply PWM (only one direction)
	TIM1->CCR1 = cmd;
	TIM1->CCR2 = cmd;
}



