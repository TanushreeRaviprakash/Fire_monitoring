///**
//******************************************************************************
//* @file    mq2_sensor.c
//* @brief   MQ2 Gas Sensor driver using ADC and FreeRTOS
//* @details This module interfaces with the MQ2 gas sensor through the ADC. It reads
//*          analog values, converts them into PPM estimates (LPG, CO, Smoke),
//*          and communicates the data to other tasks using a FreeRTOS queue.
//*
//* @addtogroup MQ2_Sensor_Driver
//* @{
//******************************************************************************
//*/

#include "mq2_sensor.h"
#include "task_handler.h"
#include "main.h"
#include "sensor_task.h"
#include "cmsis_os2.h"
//#include "modbus_slave.hpp"
extern uint8_t* Modbus_GetHoldingRegister(uint8_t index);

/* =========================== RTOS Handles =============================== */

extern osMessageQueueId_t sensorQueue;
osThreadId_t mq2_task;
osSemaphoreId_t adc_semaphore;
extern osThreadId_t get_dht_task_handle(void);

/* =========================== Task Attributes ============================ */
const osThreadAttr_t mq2_task_attributes = {
  .name = "mq2_task",
  .stack_size = 1024 * 2,
  .priority = (osPriority_t) osPriorityNormal1,
};

/* =========================== Internal Variables ========================= */
volatile uint32_t current_adc_val = 0;
char txBuf[200];

/* =========================== ADC IRQ Handler ============================ */
void Handle_ADC2_Conversion(){
	current_adc_val = HAL_ADC_GetValue(&hadc2);
	osSemaphoreRelease(adc_semaphore);  // CMSIS-RTOS2 safe ISR call
}

/* =========================== MQ2 Sensor Logic =========================== */
void print_uart(const char *msg) {
    HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
}

void MQ2_create(MQ2 *sensor) {
    sensor->LPGCurve[0] = 2.3; sensor->LPGCurve[1] = 0.21; sensor->LPGCurve[2] = -0.47;
    sensor->COCurve[0] = 2.3;  sensor->COCurve[1] = 0.72;  sensor->COCurve[2] = -0.34;
    sensor->SmokeCurve[0] = 2.3; sensor->SmokeCurve[1] = 0.53; sensor->SmokeCurve[2] = -0.44;
    sensor->Ro = -1.0;
    sensor->lastReadTime = 0;
}

MQ2Status_t MQ2_begin(MQ2 *sensor) {
	sensor->Ro = MQ2_MQCalibration(sensor);
	if (sensor->Ro <= 0.0f) return MQ2_ERROR_RESISTANCE_CALC;
	snprintf(txBuf, sizeof(txBuf), "Ro: %f kohm\r\n\r\n", sensor->Ro);
	print_uart(txBuf);
	osDelay(50);
	return MQ2_OK;
}

void MQ2_close(MQ2 *sensor) {
	sensor->Ro = -1.0;
	memset(sensor->values, 0, sizeof(sensor->values));
}

bool MQ2_checkCalibration(MQ2 *sensor) {
	if (sensor->Ro < 0.0) {
		print_uart("Device not calibrated.\r\n");
		return false;
	}
	return true;
}

float* MQ2_read(MQ2 *sensor, bool print) {
	if (!MQ2_checkCalibration(sensor)) return NULL;

	sensor->values[0] = MQ2_MQGetPercentage(sensor->LPGCurve, sensor);
	sensor->values[1] = MQ2_MQGetPercentage(sensor->COCurve, sensor);
	sensor->values[2] = MQ2_MQGetPercentage(sensor->SmokeCurve, sensor);
	sensor->lastReadTime = HAL_GetTick();

	if (print) {
		snprintf(txBuf, sizeof(txBuf), "LPG: %.2f ppm | CO: %.2f ppm | Smoke: %.2f ppm\r\n",
		         sensor->values[0], sensor->values[1], sensor->values[2]);
		print_uart(txBuf);
	}
	return sensor->values;
}

float MQ2_readLPG(MQ2 *sensor) {
	if (!MQ2_checkCalibration(sensor)) return 0.0;
	if (HAL_GetTick() < (sensor->lastReadTime + READ_DELAY) && sensor->values[0] > 0)
		return sensor->values[0];
	else
		return (sensor->values[0] = MQ2_MQGetPercentage(sensor->LPGCurve, sensor));
}

float MQ2_readCO(MQ2 *sensor) {
	if (!MQ2_checkCalibration(sensor)) return 0.0;
	if (HAL_GetTick() < (sensor->lastReadTime + READ_DELAY) && sensor->values[1] > 0)
		return sensor->values[1];
	else
		return (sensor->values[1] = MQ2_MQGetPercentage(sensor->COCurve, sensor));
}

float MQ2_readSmoke(MQ2 *sensor) {
	if (!MQ2_checkCalibration(sensor)) return 0.0;
	if (HAL_GetTick() < (sensor->lastReadTime + READ_DELAY) && sensor->values[2] > 0)
		return sensor->values[2];
	else
		return (sensor->values[2] = MQ2_MQGetPercentage(sensor->SmokeCurve, sensor));
}

/* =========================== Math Core ============================ */

float MQ2_MQResistanceCalculation(int raw_adc) {
	if (raw_adc < 100) return 0.0f;
	float flt_adc = (float) raw_adc;
	return RL_VALUE * (4095.0f - flt_adc) / flt_adc;
}

float MQ2_MQCalibration(MQ2 *sensor) {
	float val = 0.0f;
	for (int i = 0; i < CALIBARAION_SAMPLE_TIMES; i++) {
		osSemaphoreAcquire(adc_semaphore, 0);
		HAL_ADC_Start_IT(&hadc2);
		osSemaphoreAcquire(adc_semaphore, osWaitForever);
		val += MQ2_MQResistanceCalculation(current_adc_val);
		HAL_Delay(CALIBRATION_SAMPLE_INTERVAL);
	}
	val = val / ((float)CALIBARAION_SAMPLE_TIMES);
	return val / RO_CLEAN_AIR_FACTOR;
}

float MQ2_MQRead(MQ2 *sensor) {
	osSemaphoreAcquire(adc_semaphore, 0);
	HAL_ADC_Start_IT(&hadc2);
	osSemaphoreAcquire(adc_semaphore, osWaitForever);
	return MQ2_MQResistanceCalculation(current_adc_val);
}

float MQ2_MQGetPercentage(float *pcurve, MQ2 *sensor) {
	float rs = MQ2_MQRead(sensor);
	if (rs <= 0.0f) return -1.0f;
	float rs_ro_ratio = rs / sensor->Ro;
	return pow(10.0f, ((log(rs_ro_ratio) - pcurve[1]) / pcurve[2]) + pcurve[0]);
}

/* =========================== MQ2 RTOS Task ============================ */

void mq2Task(void *argument) {
	MQ2Status_t status = MQ2_OK;
	MQ2 sensor;
	MQ2_create(&sensor);
	 if (MQ2_begin(&sensor) != MQ2_OK) {
		print_uart("MQ2 Init Failed!\r\n");
		status = MQ2_INIT_FAIL;
		// Modbus

	 }

	 memcpy(Modbus_GetHoldingRegister(1), &status, 1);


	SensorData_t data;
	float lpg, co, smoke;

	while (1) {
		//osThreadSuspend(get_dht_task_handle());
		MQ2_read(&sensor, false);

		lpg = MQ2_readLPG(&sensor);
		co = MQ2_readCO(&sensor);
		smoke = MQ2_readSmoke(&sensor);

		if (lpg > 0.50f && co > 0.6f && smoke > 0.50f)
		{
			Buzzer_Medium_Warning();
			osDelay(100);
		}

		data.lpg_val = lpg;
		data.co_val = co;
		data.smoke_val = smoke;
		data.flags = lpg_valid | co_valid | smoke_valid;

		memcpy(&data_to_test[1], &lpg, sizeof(float));
		memcpy(&data_to_test[5], &co, sizeof(float));
		memcpy(&data_to_test[9], &smoke, sizeof(float));

		memcpy(Modbus_GetHoldingRegister(1), &lpg, sizeof(float));
		memcpy(Modbus_GetHoldingRegister(5), &co, sizeof(float));
		memcpy(Modbus_GetHoldingRegister(9), &smoke, sizeof(float));

		snprintf(txBuf, sizeof(txBuf),
		         "ADC: %lu | LPG: %.3f ppm | CO: %.3f ppm | Smoke: %.3f ppm\r\n",
		         current_adc_val, lpg, co, smoke);
		print_uart(txBuf);
		//osThreadResume(get_dht_task_handle());
		osDelay(2000);
	}
}

/**
 * @brief Initializes the MQ2 task and semaphore.
 */
MQ2Status_t MQ2_Sensor_Task() {
	adc_semaphore = osSemaphoreNew(1, 0, NULL);
	if (adc_semaphore == NULL) {
		print_uart("Semaphore creation failed!\r\n");
		return MQ2_ERROR_SEMAPHORE_CREATE;
	}
	mq2_task = osThreadNew(mq2Task, NULL, &mq2_task_attributes);
	if (mq2_task == NULL) {
		print_uart("MQ2 Init: Task creation failed!\r\n");
		return MQ2_ERROR_TASK_CREATE;
	}
}
