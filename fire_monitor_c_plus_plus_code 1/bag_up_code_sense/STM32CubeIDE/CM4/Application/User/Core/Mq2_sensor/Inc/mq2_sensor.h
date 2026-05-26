/**
 ******************************************************************************
 * @file    mq2_sensor.h
 * @brief   Header file for interfacing with the MQ2 gas sensor using ADC.
 *
 * This module provides definitions, macros, and function declarations to
 * operate the MQ2 gas sensor on STM32 using HAL. It supports detection of
 * LPG, CO, and Smoke gases, including calibration and periodic reading.
 *
 * @addtogroup Sensor_Drivers
 * @{
 ******************************************************************************
 */

#ifndef MQ2_SENSOR_INC_MQ2_SENSOR_H_
#define MQ2_SENSOR_INC_MQ2_SENSOR_H_

/* ================================================================================================
 *   Include Files
 * ==============================================================================================*/
#ifndef MAIN_H
#include "main.h"
#endif
#ifndef DATATYPES_H
#include "datatype.h"
#endif

#include "stdbool.h"

/* ================================================================================================
 *   External Handles
 * ==============================================================================================*/

extern char data_to_test[40];
//extern uint8_t Holding_Registers_Database[50];
extern ADC_HandleTypeDef hadc2;
extern UART_HandleTypeDef huart1;


/* ================================================================================================
 *   Configuration Macros
 * ==============================================================================================*/

# define RL_VALUE 4.620
# define RO_CLEAN_AIR_FACTOR 9.83
# define CALIBARAION_SAMPLE_TIMES 10
# define CALIBRATION_SAMPLE_INTERVAL 50
# define READ_SAMPLE_TIMES 5
# define READ_SAMPLE_INTERVAL 50
# define READ_DELAY 10000


/* ================================================================================================
 *   Data Structures
 * ==============================================================================================*/

/**
 * @brief MQ2 sensor data structure.
 */
typedef struct {
    float LPGCurve[3];
    float COCurve[3];
    float SmokeCurve[3];
    float Ro;
    float values[3];
    int lastReadTime;
} MQ2;

typedef enum {
	MQ2_OK = 0,
	MQ2_ERROR_SEMAPHORE_CREATE,
	MQ2_ERROR_TASK_CREATE,
	MQ2_ERROR_ADC_START,
	MQ2_ERROR_SEMAPHORE_ACQUIRE,
	MQ2_ERROR_QUEUE_SEND,
	MQ2_ERROR_NOT_CALIBRATED,
	MQ2_ERROR_RESISTANCE_CALC,
	MQ2_INIT_FAIL
} MQ2Status_t;
/* ================================================================================================
 *   Public Function Prototypes
 * ==============================================================================================*/

extern void buzzer_stop(void);
extern void Buzzer_High_Warning(void);
extern void Buzzer_Medium_Warning(void);
extern void Buzzer_Low_Warning(void);

void MQ2_create(MQ2 *sensor);
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc2);
MQ2Status_t MQ2_begin(MQ2 *sensor);
void MQ2_close(MQ2 *sensor);
bool MQ2_checkCalibration(MQ2 *sensor);
float* MQ2_read(MQ2 *sensor, bool print);
float MQ2_readLPG(MQ2 *sensor);
float MQ2_readCO(MQ2 *sensor);
float MQ2_readSmoke(MQ2 *sensor);
float MQ2_MQResistanceCalculation(int raw_adc);
float MQ2_MQCalibration(MQ2 *sensor);
float MQ2_MQRead(MQ2 *sensor);
float MQ2_MQGetPercentage(float *pcurve, MQ2 *sensor);
void Handle_ADC2_Conversion();
MQ2Status_t MQ2_Sensor_Task();

#endif /* MQ2_SENSOR_INC_MQ2_SENSOR_H_ */
