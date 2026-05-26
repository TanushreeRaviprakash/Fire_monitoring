/*
 * sensor_task.h
 *
 *  Created on: Jul 22, 2025
 *      Author: saiv
 */

#ifndef APPLICATION_USER_CORE_SENSOR_QUEUE_INC_SENSOR_TASK_H_
#define APPLICATION_USER_CORE_SENSOR_QUEUE_INC_SENSOR_TASK_H_

#ifndef MAIN_H
#include "main.h"
#endif
#ifndef DATATYPES_H
#include "datatype.h"
#endif

#include "stdbool.h"
extern UART_HandleTypeDef huart1;

typedef struct {
	uint8_t flame_val;
	uint16_t temp_val;
	uint16_t humi_val;
	float lpg_val;
	float co_val;
	float smoke_val;
	uint8_t flags;
} SensorData_t;

#define flame_valid (1<<0)
#define temp_valid (1<<1)
#define humi_valid (1<<2)
#define lpg_valid (1<<3)
#define co_valid (1<<4)
#define smoke_valid (1<<5)

void Sensor_Task();
#endif /* APPLICATION_USER_CORE_SENSOR_QUEUE_INC_SENSOR_TASK_H_ */
