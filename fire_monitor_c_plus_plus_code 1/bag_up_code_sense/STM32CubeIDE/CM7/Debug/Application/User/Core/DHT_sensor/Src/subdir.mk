################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Application/User/Core/DHT_sensor/Src/dht_sensor.c 

C_DEPS += \
./Application/User/Core/DHT_sensor/Src/dht_sensor.d 

OBJS += \
./Application/User/Core/DHT_sensor/Src/dht_sensor.o 


# Each subdirectory must supply rules for building sources it contributes
Application/User/Core/DHT_sensor/Src/%.o Application/User/Core/DHT_sensor/Src/%.su Application/User/Core/DHT_sensor/Src/%.cyclo: ../Application/User/Core/DHT_sensor/Src/%.c Application/User/Core/DHT_sensor/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DCORE_CM7 -DUSE_HAL_DRIVER -DUSE_BPP=24 -DSTM32H747xx -DUSE_PWR_DIRECT_SMPS_SUPPLY -c -I../../../CM7/Core/Inc -I../../../CM7/TouchGFX/App -I../../../CM7/TouchGFX/target/generated -I../../../CM7/TouchGFX/target -I../../../Drivers/BSP/Components/Common -I../../../Drivers/BSP/STM32H747I-Discovery -I../../../Drivers/STM32H7xx_HAL_Driver/Inc -I../../../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../../../Middlewares/Third_Party/FreeRTOS/Source/include -I../../../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../../../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../../../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../../../Drivers/CMSIS/Include -I../../../Drivers/BSP/Components -I../../../CM7/LIBJPEG/App -I../../../CM7/LIBJPEG/Target -I../../../Utilities/JPEG -I../../../Middlewares/Third_Party/LibJPEG/include -I../../CM7/../../CM7/Middlewares/ST/touchgfx/framework/include -I../../CM7/../../CM7/TouchGFX/generated/fonts/include -I../../CM7/../../CM7/TouchGFX/generated/gui_generated/include -I../../CM7/../../CM7/TouchGFX/generated/images/include -I../../CM7/../../CM7/TouchGFX/generated/texts/include -I../../CM7/../../CM7/TouchGFX/generated/videos/include -I../../CM7/../../CM7/TouchGFX/gui/include -I"D:/Fire Monitoring/bag_up_code_sense/STM32CubeIDE/CM7/Application/User/Core/DHT_sensor" -I"D:/Fire Monitoring/bag_up_code_sense/STM32CubeIDE/CM7/Application/User/Core/DHT_sensor/Inc" -I"D:/Fire Monitoring/bag_up_code_sense/STM32CubeIDE/CM7/Application/User/Core/DHT_sensor/Src" -I"D:/Fire Monitoring/bag_up_code_sense/STM32CubeIDE/CM7/Device_Abstraction_Layer/Dual_Core_IPC/Inc" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Application-2f-User-2f-Core-2f-DHT_sensor-2f-Src

clean-Application-2f-User-2f-Core-2f-DHT_sensor-2f-Src:
	-$(RM) ./Application/User/Core/DHT_sensor/Src/dht_sensor.cyclo ./Application/User/Core/DHT_sensor/Src/dht_sensor.d ./Application/User/Core/DHT_sensor/Src/dht_sensor.o ./Application/User/Core/DHT_sensor/Src/dht_sensor.su

.PHONY: clean-Application-2f-User-2f-Core-2f-DHT_sensor-2f-Src

