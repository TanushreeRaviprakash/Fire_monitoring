/*
 * buzzer.h
 *
 *  Created on: Aug 10, 2025
 *      Author: saiv
 */

#ifndef APPLICATION_USER_CORE_BUZZER_INC_BUZZER_H_
#define APPLICATION_USER_CORE_BUZZER_INC_BUZZER_H_


#include "main.h"

#define BUZZER_PORT     GPIOA
#define BUZZER_PIN      GPIO_PIN_11
extern TIM_HandleTypeDef htim5;
void Buzzer_Init(void);
void Buzzer_Beep(uint32_t freq_hz, uint32_t duration_ms);
extern void delay_us(uint16_t us);
void Buzzer_Low_Warning(void);
void Buzzer_Medium_Warning(void);
void Buzzer_High_Warning(void);
void buzzer_stop(void);



#endif /* APPLICATION_USER_CORE_BUZZER_INC_BUZZER_H_ */
