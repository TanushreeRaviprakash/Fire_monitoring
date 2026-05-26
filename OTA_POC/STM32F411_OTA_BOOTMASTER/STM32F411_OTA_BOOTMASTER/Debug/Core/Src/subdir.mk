################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (10.3-2021.10)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/cmox_low_level.c \
../Core/Src/external_flash_memory.c \
../Core/Src/gsm_application.c \
../Core/Src/hmac_cryptographic_application.c \
../Core/Src/led_application.c \
../Core/Src/main.c \
../Core/Src/ota_settings_application.c \
../Core/Src/program_flash_driver.c \
../Core/Src/stm32f4xx_hal_msp.c \
../Core/Src/stm32f4xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32f4xx.c 

OBJS += \
./Core/Src/cmox_low_level.o \
./Core/Src/external_flash_memory.o \
./Core/Src/gsm_application.o \
./Core/Src/hmac_cryptographic_application.o \
./Core/Src/led_application.o \
./Core/Src/main.o \
./Core/Src/ota_settings_application.o \
./Core/Src/program_flash_driver.o \
./Core/Src/stm32f4xx_hal_msp.o \
./Core/Src/stm32f4xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32f4xx.o 

C_DEPS += \
./Core/Src/cmox_low_level.d \
./Core/Src/external_flash_memory.d \
./Core/Src/gsm_application.d \
./Core/Src/hmac_cryptographic_application.d \
./Core/Src/led_application.d \
./Core/Src/main.d \
./Core/Src/ota_settings_application.d \
./Core/Src/program_flash_driver.d \
./Core/Src/stm32f4xx_hal_msp.d \
./Core/Src/stm32f4xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32f4xx.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/mwasimarfath/Desktop/OTA_SVN_CODES/STM32F411_OTA_BOOTMASTER/Middlewares/ST/STM32_Cryptographic/include" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/cmox_low_level.d ./Core/Src/cmox_low_level.o ./Core/Src/cmox_low_level.su ./Core/Src/external_flash_memory.d ./Core/Src/external_flash_memory.o ./Core/Src/external_flash_memory.su ./Core/Src/gsm_application.d ./Core/Src/gsm_application.o ./Core/Src/gsm_application.su ./Core/Src/hmac_cryptographic_application.d ./Core/Src/hmac_cryptographic_application.o ./Core/Src/hmac_cryptographic_application.su ./Core/Src/led_application.d ./Core/Src/led_application.o ./Core/Src/led_application.su ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/ota_settings_application.d ./Core/Src/ota_settings_application.o ./Core/Src/ota_settings_application.su ./Core/Src/program_flash_driver.d ./Core/Src/program_flash_driver.o ./Core/Src/program_flash_driver.su ./Core/Src/stm32f4xx_hal_msp.d ./Core/Src/stm32f4xx_hal_msp.o ./Core/Src/stm32f4xx_hal_msp.su ./Core/Src/stm32f4xx_it.d ./Core/Src/stm32f4xx_it.o ./Core/Src/stm32f4xx_it.su ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_stm32f4xx.d ./Core/Src/system_stm32f4xx.o ./Core/Src/system_stm32f4xx.su

.PHONY: clean-Core-2f-Src

