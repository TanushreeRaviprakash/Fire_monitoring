################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Device_Abstraction_Layer/Dual_Core_IPC/Src/cm7_dual_core_ipc.c \
../Device_Abstraction_Layer/Dual_Core_IPC/Src/dual_core_ipc_device_abstraction.c 

C_DEPS += \
./Device_Abstraction_Layer/Dual_Core_IPC/Src/cm7_dual_core_ipc.d \
./Device_Abstraction_Layer/Dual_Core_IPC/Src/dual_core_ipc_device_abstraction.d 

OBJS += \
./Device_Abstraction_Layer/Dual_Core_IPC/Src/cm7_dual_core_ipc.o \
./Device_Abstraction_Layer/Dual_Core_IPC/Src/dual_core_ipc_device_abstraction.o 


# Each subdirectory must supply rules for building sources it contributes
Device_Abstraction_Layer/Dual_Core_IPC/Src/%.o Device_Abstraction_Layer/Dual_Core_IPC/Src/%.su Device_Abstraction_Layer/Dual_Core_IPC/Src/%.cyclo: ../Device_Abstraction_Layer/Dual_Core_IPC/Src/%.c Device_Abstraction_Layer/Dual_Core_IPC/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DCORE_CM7 -DUSE_HAL_DRIVER -DUSE_BPP=24 -DSTM32H747xx -DUSE_PWR_DIRECT_SMPS_SUPPLY -c -I../../../CM7/Core/Inc -I../../../CM7/TouchGFX/App -I../../../CM7/TouchGFX/target/generated -I../../../CM7/TouchGFX/target -I../../../Drivers/BSP/Components/Common -I../../../Drivers/BSP/STM32H747I-Discovery -I../../../Drivers/STM32H7xx_HAL_Driver/Inc -I../../../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../../../Middlewares/Third_Party/FreeRTOS/Source/include -I../../../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../../../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../../../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../../../Drivers/CMSIS/Include -I../../../Drivers/BSP/Components -I../../../CM7/LIBJPEG/App -I../../../CM7/LIBJPEG/Target -I../../../Utilities/JPEG -I../../../Middlewares/Third_Party/LibJPEG/include -I../../CM7/../../CM7/Middlewares/ST/touchgfx/framework/include -I../../CM7/../../CM7/TouchGFX/generated/fonts/include -I../../CM7/../../CM7/TouchGFX/generated/gui_generated/include -I../../CM7/../../CM7/TouchGFX/generated/images/include -I../../CM7/../../CM7/TouchGFX/generated/texts/include -I../../CM7/../../CM7/TouchGFX/generated/videos/include -I../../CM7/../../CM7/TouchGFX/gui/include -I"D:/Fire Monitoring/bag_up_code_sense/STM32CubeIDE/CM7/Application/User/Core/DHT_sensor" -I"D:/Fire Monitoring/bag_up_code_sense/STM32CubeIDE/CM7/Application/User/Core/DHT_sensor/Inc" -I"D:/Fire Monitoring/bag_up_code_sense/STM32CubeIDE/CM7/Application/User/Core/DHT_sensor/Src" -I"D:/Fire Monitoring/bag_up_code_sense/STM32CubeIDE/CM7/Device_Abstraction_Layer/Dual_Core_IPC/Inc" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Device_Abstraction_Layer-2f-Dual_Core_IPC-2f-Src

clean-Device_Abstraction_Layer-2f-Dual_Core_IPC-2f-Src:
	-$(RM) ./Device_Abstraction_Layer/Dual_Core_IPC/Src/cm7_dual_core_ipc.cyclo ./Device_Abstraction_Layer/Dual_Core_IPC/Src/cm7_dual_core_ipc.d ./Device_Abstraction_Layer/Dual_Core_IPC/Src/cm7_dual_core_ipc.o ./Device_Abstraction_Layer/Dual_Core_IPC/Src/cm7_dual_core_ipc.su ./Device_Abstraction_Layer/Dual_Core_IPC/Src/dual_core_ipc_device_abstraction.cyclo ./Device_Abstraction_Layer/Dual_Core_IPC/Src/dual_core_ipc_device_abstraction.d ./Device_Abstraction_Layer/Dual_Core_IPC/Src/dual_core_ipc_device_abstraction.o ./Device_Abstraction_Layer/Dual_Core_IPC/Src/dual_core_ipc_device_abstraction.su

.PHONY: clean-Device_Abstraction_Layer-2f-Dual_Core_IPC-2f-Src

