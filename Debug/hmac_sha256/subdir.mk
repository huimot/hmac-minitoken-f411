################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../hmac_sha256/hmac_sha256.c \
../hmac_sha256/sha256.c 

OBJS += \
./hmac_sha256/hmac_sha256.o \
./hmac_sha256/sha256.o 

C_DEPS += \
./hmac_sha256/hmac_sha256.d \
./hmac_sha256/sha256.d 


# Each subdirectory must supply rules for building sources it contributes
hmac_sha256/%.o hmac_sha256/%.su hmac_sha256/%.cyclo: ../hmac_sha256/%.c hmac_sha256/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../USB_DEVICE/App -I../USB_DEVICE/Target -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CustomHID/Inc -I"/home/tom/STM32CubeIDE/workspace_1.18.0/hmac-minitoken-f411/hmac_sha256" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-hmac_sha256

clean-hmac_sha256:
	-$(RM) ./hmac_sha256/hmac_sha256.cyclo ./hmac_sha256/hmac_sha256.d ./hmac_sha256/hmac_sha256.o ./hmac_sha256/hmac_sha256.su ./hmac_sha256/sha256.cyclo ./hmac_sha256/sha256.d ./hmac_sha256/sha256.o ./hmac_sha256/sha256.su

.PHONY: clean-hmac_sha256

