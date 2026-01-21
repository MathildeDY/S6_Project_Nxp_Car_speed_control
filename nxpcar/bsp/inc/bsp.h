/*
 * bsp.h
 *
 *  Created on: Apr 2, 2025
 *      Author: mathilde.dyla
 */

#ifndef INC_BSP_H_
#define INC_BSP_H_

#include "stm32f0xx.h"


/*
 * Input Capture timer
 */
//void Encodeur_Init 			(void);
void Encoder_Init_freq		(void);

/*
 * Debug Console init
 */
void	BSP_Console_Init	(void);

/*
 * Interrupt NVIC Init
 */
void	BSP_NVIC_Init		(void);

/*
 * PWM for motor control
 */
void	BSP_TIMER_PWM_Init			(void);
void	MOTOR_Cmd_Update			(int16_t cmd);

void 	BSP_ADC_Init (void);

void BSP_DELAY_ms	(uint32_t delay);

#endif /* INC_BSP_H_ */
