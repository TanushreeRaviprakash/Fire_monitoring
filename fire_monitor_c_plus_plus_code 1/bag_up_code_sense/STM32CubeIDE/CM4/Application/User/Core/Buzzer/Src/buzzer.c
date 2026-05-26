/*
 * buzzer.c
 *
 *  Created on: Aug 10, 2025
 *      Author: saiv
 */

#include "buzzer.h"
#include "main.h"

volatile uint8_t buzzer_flag =0;

//void delay_us(uint16_t us)
//{
//    __HAL_TIM_SET_COUNTER(&htim5, 0);  // reset counter
//    while (__HAL_TIM_GET_COUNTER(&htim5) < us);  // wait till count reaches the delay
//}

void Buzzer_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();  // Adjust if your buzzer is on a different port

    GPIO_InitStruct.Pin = BUZZER_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(BUZZER_PORT, &GPIO_InitStruct);

    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);
}

void Buzzer_Beep(uint32_t freq_hz, uint32_t duration_ms)
{
    if (freq_hz < 50 || freq_hz > 10000) return;  // prevent invalid frequencies

    uint32_t half_period_us = 1000000 / (freq_hz * 2);
    uint32_t cycles = (freq_hz * duration_ms) / 1000;

    for (uint32_t i = 0; i < cycles; i++)
    {
        HAL_GPIO_TogglePin(BUZZER_PORT, BUZZER_PIN);
        delay_us(half_period_us);
    }

    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);
}

void Buzzer_Low_Warning(void)
{

    for (int i = 0; i < 5; i++) {
        Buzzer_Beep(2000, 200);
        osDelay(200);

    }
}

void Buzzer_Medium_Warning(void)
{

	for (int i = 0; i < 5; i++) {
        Buzzer_Beep(3000, 400);
        osDelay(300);

    }
}

void Buzzer_High_Warning(void)
{

    for (int i = 0; i < 5; i++) {
        Buzzer_Beep(4000, 500);
        osDelay(200);
    }
}

void buzzer_stop(void)
{
    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);
}

