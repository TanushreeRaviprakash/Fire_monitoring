################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Application/User/Core/Buzzer/Src/buzzer.c 

C_DEPS += \
./Application/User/Core/Buzzer/Src/buzzer.d 

OBJS += \
./Application/User/Core/Buzzer/Src/buzzer.o 


# Each subdirectory must supply rules for building sources it contributes
Application/User/Core/Buzzer/Src/%.o Application/User/Core/Buzzer/Src/%.su Application/User/Core/Buzzer/Src/%.cyclo: ../Application/User/Core/Buzzer/Src/%.c Application/User/Core/Buzzer/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DCORE_CM4 -DUSE_HAL_DRIVER -DSTM32H747xx -DUSE_PWR_DIRECT_SMPS_SUPPLY -c -I../../../CM4/Core/Inc -I../../../Drivers/BSP/Components -I../../../Drivers/STM32H7xx_HAL_Driver/Inc -I../../../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../../../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../../../Drivers/CMSIS/Include -I../../../Middlewares/Third_Party/FreeRTOS/Source/include -I../../../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../../../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Device_Abstraction_Layer/Dual_Core_IPC/Inc" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/Flame_sensor" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/Flame_sensor/Src" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/Flame_sensor/Inc" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/Mq2_sensor/Src" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/Mq2_sensor/Inc" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/Mq2_sensor" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/DHT_sensor" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/DHT_sensor/Inc" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/DHT_sensor/Src" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/Inc" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/sensor_queue/Inc" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/sensor_queue/Src" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/sensor_queue" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/Modbus/Inc" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/Modbus/Src" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/Modbus" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/RTC_Date_Time/Inc" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/RTC_Date_Time/Src" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/RTC_Date_Time" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/Buzzer" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/Buzzer/Inc" -I"D:/New_folder/3_sensors_working_11-08-2025/STM32CubeIDE/CM4/Application/User/Core/Buzzer/Src" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Application-2f-User-2f-Core-2f-Buzzer-2f-Src

clean-Application-2f-User-2f-Core-2f-Buzzer-2f-Src:
	-$(RM) ./Application/User/Core/Buzzer/Src/buzzer.cyclo ./Application/User/Core/Buzzer/Src/buzzer.d ./Application/User/Core/Buzzer/Src/buzzer.o ./Application/User/Core/Buzzer/Src/buzzer.su

.PHONY: clean-Application-2f-User-2f-Core-2f-Buzzer-2f-Src

