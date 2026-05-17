################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../hmac_sha256/examples/hmac_c_example.c 

OBJS += \
./hmac_sha256/examples/hmac_c_example.o 

C_DEPS += \
./hmac_sha256/examples/hmac_c_example.d 


# Each subdirectory must supply rules for building sources it contributes
hmac_sha256/examples/%.o hmac_sha256/examples/%.su hmac_sha256/examples/%.cyclo: ../hmac_sha256/examples/%.c hmac_sha256/examples/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../USB_DEVICE/App -I../USB_DEVICE/Target -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CustomHID/Inc -I"/home/tom/STM32CubeIDE/workspace_1.18.0/hmac-minitoken-f411/hmac_sha256" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-hmac_sha256-2f-examples

clean-hmac_sha256-2f-examples:
	-$(RM) ./hmac_sha256/examples/hmac_c_example.cyclo ./hmac_sha256/examples/hmac_c_example.d ./hmac_sha256/examples/hmac_c_example.o ./hmac_sha256/examples/hmac_c_example.su

.PHONY: clean-hmac_sha256-2f-examples

