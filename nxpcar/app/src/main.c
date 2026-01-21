/*
 * main.c
 *
 *  Created on: Apr 2, 2025
 *      Author: mathilde.dyla
 */

#include "stm32f0xx.h"
#include "main.h"
#include "bsp.h"
#include "conversion_speed.h"

// Configure System Clock
static void SystemClock_Config(void);

// Global variables
uint16_t speed;
uint16_t pwm;
uint16_t input=0;
uint8_t state = 0;
uint8_t system_delay = 20;
uint8_t timebase_irq;
uint16_t speedPWM;
uint16_t adc_buffer;
double epsilon=0;
double updated_command;
double Kp = 1.4;
double Ki = 0.04;
double sum_errors = 0;


int main()
{
	SystemClock_Config();

	// Configure SysTick at 100ms (10Hz) interrupt period
	while(SysTick_Config(SystemCoreClock/10) != 0);

	// Initialize Debug Console
	BSP_Console_Init();

	// Init PWM for motor control
	BSP_TIMER_PWM_Init();

	// Let time for the motor configuration with the STM before sending commands
	BSP_DELAY_ms(5000);

	// Needed to use the potentiometer for PWM regulation
	// BSP_ADC_Init();

	// Initialization for Input Capture
	Encoder_Init_freq();

	// Initialize NVIC
	BSP_NVIC_Init();

	my_printf("Console ready!\r\n");

	while(1){

		// Update every 5ms
		while (!timebase_irq);
		timebase_irq = 0;

		// Test for PI
		switch(state) {

			case 0:
				// Motor on
				if (system_delay == 0) {
					state = 1;
					system_delay = 40; // 4s
					input = 1530; // 1530 PWM ~= 18 car speed
					sum_errors = 0;
				}
				break;

			case 1:
				// Motor stopped
				if (system_delay == 0) {
					state = 0;
					system_delay = 20; // 2s
					input = 1490;
					sum_errors = 0;
				}
				break;
		}

		/* ***************************** PI *************************** */

		/* PROPORTIONAL */
		speedPWM = Speed_PWM[speed]; /* Transforms speed 0->100 into PWM 1500->1700 with lookup table*/
		epsilon = (input - speedPWM);

		/* INTEGRATED */
		sum_errors += epsilon;

		updated_command = Kp*epsilon + Ki*sum_errors;

		MOTOR_Cmd_Update((int16_t)updated_command + 1494);
		my_printf("speed : %05d \r\n", speed);
		/* ************************************************************************ */

		/* *************** MOTOR CONTROL ONLY ******************************* */
//		MOTOR_Cmd_Update(1500); // Value between 1500 and 1700
//		my_printf("speed : %05d \r\n", speed);
		/* ********************************************************* */

		/* ****************** POTENTIOMETER ************************ */
//		pwm = (ADC1->DR / 20) + 1494;
//		MOTOR_Cmd_Update(pwm);
//		my_printf("speed : %05d \r\n", speed);
		/* ******************************************************** */
	}

}

/*
 * 	Clock configuration for the Nucleo STM32F072RB board
 * 	HSE input Bypass Mode 			-> 8MHz
 * 	SYSCLK, AHB, APB1 			-> 48MHz
 *  	PA8 as MCO with /16 prescaler 		-> 3MHz
 *
 *  Laurent Latorre - 05/08/2017
 */

static void SystemClock_Config()
{
	uint32_t	HSE_Status;
	uint32_t	PLL_Status;
	uint32_t	SW_Status;
	uint32_t	timeout = 0;
	timeout = 1000000;
	// Start HSE in Bypass Mode
	RCC->CR |= RCC_CR_HSEBYP;
	RCC->CR |= RCC_CR_HSEON;
	// Wait until HSE is ready
	do
	{
		HSE_Status = RCC->CR & RCC_CR_HSERDY_Msk;
		timeout--;
	} while ((HSE_Status == 0) && (timeout > 0));
	// Select HSE as PLL input source
	RCC->CFGR &= ~RCC_CFGR_PLLSRC_Msk;
	RCC->CFGR |= (0x02 <<RCC_CFGR_PLLSRC_Pos);
	// Set PLL PREDIV to /1
	RCC->CFGR2 = 0x00000000;
	// Set PLL MUL to x6
	RCC->CFGR &= ~RCC_CFGR_PLLMUL_Msk;
	RCC->CFGR |= (0x04 <<RCC_CFGR_PLLMUL_Pos);
	// Enable the main PLL
	RCC-> CR |= RCC_CR_PLLON;
	// Wait until PLL is ready
	do
	{
		PLL_Status = RCC->CR & RCC_CR_PLLRDY_Msk;
		timeout--;
	} while ((PLL_Status == 0) && (timeout > 0));
        // Set AHB prescaler to /1
	RCC->CFGR &= ~RCC_CFGR_HPRE_Msk;
	RCC->CFGR |= RCC_CFGR_HPRE_DIV1;
	//Set APB1 prescaler to /1
	RCC->CFGR &= ~RCC_CFGR_PPRE_Msk;
	RCC->CFGR |= RCC_CFGR_PPRE_DIV1;
	// Enable FLASH Prefetch Buffer and set Flash Latency
	FLASH->ACR = FLASH_ACR_PRFTBE | FLASH_ACR_LATENCY;
	/* --- Until this point, MCU was still clocked by HSI at 8MHz ---*/
	/* --- Switching to PLL at 48MHz Now!  Fasten your seat belt! ---*/
	// Select the main PLL as system clock source
	RCC->CFGR &= ~RCC_CFGR_SW;
	RCC->CFGR |= RCC_CFGR_SW_PLL;
	// Wait until PLL becomes main switch input
	do
	{
		SW_Status = (RCC->CFGR & RCC_CFGR_SWS_Msk);
		timeout--;
	} while ((SW_Status != RCC_CFGR_SWS_PLL) && (timeout > 0));
	/* --- Here we go! ---*/
	/*--- Use PA8 as MCO output at 48/16 = 3MHz ---*/
	// Set MCO source as SYSCLK (48MHz)
	RCC->CFGR &= ~RCC_CFGR_MCO_Msk;
	RCC->CFGR |=  RCC_CFGR_MCOSEL_SYSCLK;
	// Set MCO prescaler to /16 -> 3MHz
	RCC->CFGR &= ~RCC_CFGR_MCOPRE_Msk;
	RCC->CFGR |=  RCC_CFGR_MCOPRE_DIV16;
	// Enable GPIOA clock
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
	// Configure PA8 as Alternate function
	GPIOA->MODER &= ~GPIO_MODER_MODER8_Msk;
	GPIOA->MODER |= (0x02 <<GPIO_MODER_MODER8_Pos);
	// Set to AF0 (MCO output)
	GPIOA->AFR[1] &= ~(0x0000000F);
	GPIOA->AFR[1] |=  (0x00000000);
	// Update SystemCoreClock global variable
	SystemCoreClockUpdate();
}
