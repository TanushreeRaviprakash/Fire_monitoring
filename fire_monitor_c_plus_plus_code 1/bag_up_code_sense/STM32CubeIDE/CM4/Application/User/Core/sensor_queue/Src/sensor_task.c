/*
 * sensor_task.c
 *
 *  Created on: Jul 22, 2025
 *      Author: saiv
 */

#include "sensor_task.h"
#include "cmsis_os2.h"
#include <stdio.h>
#include "dht_sensor.h"
//char txBuf[200];

osThreadId_t sensor_display;


const osThreadAttr_t sensor_display_attributes = {
  .name = "sensor_display",
  .stack_size = 1024*2,
  .priority = (osPriority_t) osPriorityNormal,
};

extern osMessageQueueId_t sensorQueue;

//void print_uart(char *msg) {
//  HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
//}

SensorData_t latest;

void SensorDisplayTask(void *pvParameters)
{
	char sensor_data_buffer[100];
    SensorData_t received;

    while (1)
    {
        if (osMessageQueueGet(sensorQueue, &received, NULL, osWaitForever) == osOK)
        {
            // Update only the values that are valid
            if (received.flags & temp_valid)
                latest.temp_val = received.temp_val;

            if (received.flags & humi_valid)
                latest.humi_val = received.humi_val;

            if (received.flags & lpg_valid)
                latest.lpg_val = received.lpg_val;

            if (received.flags & co_valid)
                latest.co_val = received.co_val;

            if (received.flags & smoke_valid)
                latest.smoke_val = received.smoke_val;

            if (received.flags & flame_valid)
                latest.flame_val = received.flame_val;

            // Print / send / display the latest updated values
            snprintf(sensor_data_buffer, sizeof(sensor_data_buffer),
            		" Queue_Data is Temp: %d C, Hum: %d %%, LPG: %.3f ppm,CO: %.3f ppm,smoke: %.3f ppm Flame: %d\n",
                latest.temp_val,
                latest.humi_val,
                latest.lpg_val,
				latest.co_val,
				latest.smoke_val,
                latest.flame_val);

            print_uart(sensor_data_buffer);
        }
    }
}

void Sensor_Task() {
	sensor_display = osThreadNew(SensorDisplayTask, NULL, &sensor_display_attributes);
}



