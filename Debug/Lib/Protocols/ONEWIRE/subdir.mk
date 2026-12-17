################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Lib/Protocols/ONEWIRE/ONEWIRE.c 

OBJS += \
./Lib/Protocols/ONEWIRE/ONEWIRE.o 

C_DEPS += \
./Lib/Protocols/ONEWIRE/ONEWIRE.d 


# Each subdirectory must supply rules for building sources it contributes
Lib/Protocols/ONEWIRE/%.o Lib/Protocols/ONEWIRE/%.su Lib/Protocols/ONEWIRE/%.cyclo: ../Lib/Protocols/ONEWIRE/%.c Lib/Protocols/ONEWIRE/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F446RETx -c -I"C:/Users/mponanwess/Downloads/ETRS905_TP-main (2)/ETRS905_TP-main/ETRS905_TP-main/Inc" -I"C:/Users/mponanwess/Downloads/ETRS905_TP-main (2)/ETRS905_TP-main/ETRS905_TP-main/Lib/Components/DS18B20" -I"C:/Users/mponanwess/Downloads/ETRS905_TP-main (2)/ETRS905_TP-main/ETRS905_TP-main/Lib/Protocols/I2C" -I"C:/Users/mponanwess/Downloads/ETRS905_TP-main (2)/ETRS905_TP-main/ETRS905_TP-main/Lib/Protocols/ONEWIRE" -I"C:/Users/mponanwess/Downloads/ETRS905_TP-main (2)/ETRS905_TP-main/ETRS905_TP-main/Lib/Protocols/SPI" -I"C:/Users/mponanwess/Downloads/ETRS905_TP-main (2)/ETRS905_TP-main/ETRS905_TP-main/Drivers/CMSIS/Device/ST/STM32F4xx/Include" -I"C:/Users/mponanwess/Downloads/ETRS905_TP-main (2)/ETRS905_TP-main/ETRS905_TP-main/Drivers/CMSIS/Include" -I"C:/Users/mponanwess/Downloads/ETRS905_TP-main (2)/ETRS905_TP-main/ETRS905_TP-main/Lib/Components/SX1272" -I"C:/Users/mponanwess/Downloads/ETRS905_TP-main (2)/ETRS905_TP-main/ETRS905_TP-main/Lib/Application" -I"C:/Users/mponanwess/Downloads/ETRS905_TP-main (2)/ETRS905_TP-main/ETRS905_TP-main/Lib" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Lib-2f-Protocols-2f-ONEWIRE

clean-Lib-2f-Protocols-2f-ONEWIRE:
	-$(RM) ./Lib/Protocols/ONEWIRE/ONEWIRE.cyclo ./Lib/Protocols/ONEWIRE/ONEWIRE.d ./Lib/Protocols/ONEWIRE/ONEWIRE.o ./Lib/Protocols/ONEWIRE/ONEWIRE.su

.PHONY: clean-Lib-2f-Protocols-2f-ONEWIRE

