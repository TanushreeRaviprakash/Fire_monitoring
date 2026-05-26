#include "RTC_Date_Time.h"
#include "stdio.h"
#include "string.h"

extern char data_to_test[40];
extern uint8_t Holding_Registers_Database[50];
extern UART_HandleTypeDef huart1;
extern RTC_HandleTypeDef hrtc;

// Task handle and attributes
osThreadId_t rtc_task;
osSemaphoreId_t rtcSemaphore;

const osThreadAttr_t rtc_task_attributes = {
    .name = "RTC_task",
    .stack_size = 1024*2,
    .priority = (osPriority_t) osPriorityNormal1,
};

void RTC_Task(void *argument)
{
    RTC_TimeTypeDef time;
    RTC_DateTypeDef date;
    char msg[100];

    const char* weekDays[8] = {
        "", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"
    };

    RTC_Set_Time(10, 0, 0);
    RTC_Set_Date(1, 24, 7, 25);

    while (1)
    {
        if (osSemaphoreAcquire(rtcSemaphore, osWaitForever) == osOK)
        {
            RTC_Get_Time(&time);
            RTC_Get_Date(&date);
            osSemaphoreRelease(rtcSemaphore);

            snprintf(msg, sizeof(msg),
                "Time: %02d:%02d:%02d Date: %02d/%02d/20%02d , Day: %s\r\n",
                time.Hours, time.Minutes, time.Seconds,
                date.Date, date.Month, date.Year, weekDays[date.WeekDay]);

            memcpy(&data_to_test[15], &time, sizeof(time));
            memcpy(&data_to_test[18], &date, sizeof(date));
        }

        osDelay(1000);
    }
}

void RTC_Start_Task(void)
{
    rtcSemaphore = osSemaphoreNew(1, 1, NULL);
    rtc_task = osThreadNew(RTC_Task, NULL, &rtc_task_attributes);
}

void RTC_Set_Time(uint8_t hours, uint8_t minutes, uint8_t seconds)
{
    RTC_TimeTypeDef sTime = {0};
    sTime.Hours = hours;
    sTime.Minutes = minutes;
    sTime.Seconds = seconds;
    sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
    sTime.StoreOperation = RTC_STOREOPERATION_RESET;

    if (osSemaphoreAcquire(rtcSemaphore, osWaitForever) == osOK)
    {
        if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
        {
            Error_Handler();
        }
        osSemaphoreRelease(rtcSemaphore);
    }
}

void RTC_Set_Date(uint8_t weekday, uint8_t date, uint8_t month, uint8_t year)
{
    RTC_DateTypeDef sDate = {0};
    sDate.WeekDay = weekday;
    sDate.Date = date;
    sDate.Month = month;
    sDate.Year = year;

    if (osSemaphoreAcquire(rtcSemaphore, osWaitForever) == osOK)
    {
        if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN) != HAL_OK)
        {
            Error_Handler();
        }
        osSemaphoreRelease(rtcSemaphore);
    }
}

void RTC_Get_Time(RTC_TimeTypeDef *sTime)
{
    HAL_RTC_GetTime(&hrtc, sTime, RTC_FORMAT_BIN);
}

void RTC_Get_Date(RTC_DateTypeDef *sDate)
{
    HAL_RTC_GetDate(&hrtc, sDate, RTC_FORMAT_BIN);
}
