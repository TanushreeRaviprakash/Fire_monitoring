################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Temp_hum/Src/temp_humidity.c 

C_DEPS += \
./Temp_hum/Src/temp_humidity.d 

OBJS += \
./Temp_hum/Src/temp_humidity.o 


# Each subdirectory must supply rules for building sources it contributes
Temp_hum/Src/%.o Temp_hum/Src/%.su Temp_hum/Src/%.cyclo: ../Temp_hum/Src/%.c Temp_hum/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DCORE_CM4 -DUSE_HAL_DRIVER -DSTM32H747xx -DUSE_PWR_DIRECT_SMPS_SUPPLY -c -I../../../CM4/Core/Inc -I../../../Drivers/BSP/Components -I../../../Drivers/STM32H7xx_HAL_Driver/Inc -I../../../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../../../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../../../Drivers/CMSIS/Include -I../../../Middlewares/Third_Party/FreeRTOS/Source/include -I../../../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../../../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I"D:/New_folder_4/New_folder/FMC_PROJECT/STM32CubeIDE/CM4/Device_Abstraction_Layer/Dual_Core_IPC/Inc" -I"D:/New_folder_4/New_folder/FMC_PROJECT/STM32CubeIDE/CM4/Temp_hum/Inc" -I"D:/New_folder_4/New_folder/FMC_PROJECT/STM32CubeIDE/CM4/Flame_sensor/Inc" -I"D:/New_folder_4/New_folder/FMC_PROJECT/STM32CubeIDE/CM4/Mq2_sensor" -I"D:/New_folder_4/New_folder/FMC_PROJECT/STM32CubeIDE/CM4/Mq2_sensor/Inc" -I"D:/New_folder_4/New_folder/FMC_PROJECT/STM32CubeIDE/CM4/Temp_hum" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Temp_hum-2f-Src

clean-Temp_hum-2f-Src:
	-$(RM) ./Temp_hum/Src/temp_humidity.cyclo ./Temp_hum/Src/temp_humidity.d ./Temp_hum/Src/temp_humidity.o ./Temp_hum/Src/temp_humidity.su

.PHONY: clean-Temp_hum-2f-Src

