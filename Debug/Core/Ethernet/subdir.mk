################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Ethernet/socket.c \
../Core/Ethernet/wizchip_conf.c 

OBJS += \
./Core/Ethernet/socket.o \
./Core/Ethernet/wizchip_conf.o 

C_DEPS += \
./Core/Ethernet/socket.d \
./Core/Ethernet/wizchip_conf.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Ethernet/%.o Core/Ethernet/%.su Core/Ethernet/%.cyclo: ../Core/Ethernet/%.c Core/Ethernet/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"/media/data/stm32/STM32CubeIDE/workspace_1.18.1/w5500_v1/Core/Ethernet" -I../Core/DahuaEvents -I../Core/HttpLogger -I"/media/data/stm32/STM32CubeIDE/workspace_1.18.1/w5500_v1/Core/Ethernet/W5500" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-Ethernet

clean-Core-2f-Ethernet:
	-$(RM) ./Core/Ethernet/socket.cyclo ./Core/Ethernet/socket.d ./Core/Ethernet/socket.o ./Core/Ethernet/socket.su ./Core/Ethernet/wizchip_conf.cyclo ./Core/Ethernet/wizchip_conf.d ./Core/Ethernet/wizchip_conf.o ./Core/Ethernet/wizchip_conf.su

.PHONY: clean-Core-2f-Ethernet

