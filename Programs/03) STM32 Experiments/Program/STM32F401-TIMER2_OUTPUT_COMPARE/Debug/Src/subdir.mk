################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/ADC1.c \
../Src/I2C.c \
../Src/LCD16X2.c \
../Src/SPI.c \
../Src/TIMER2.c \
../Src/USART2.c \
../Src/main.c \
../Src/syscalls.c \
../Src/sysmem.c 

OBJS += \
./Src/ADC1.o \
./Src/I2C.o \
./Src/LCD16X2.o \
./Src/SPI.o \
./Src/TIMER2.o \
./Src/USART2.o \
./Src/main.o \
./Src/syscalls.o \
./Src/sysmem.o 

C_DEPS += \
./Src/ADC1.d \
./Src/I2C.d \
./Src/LCD16X2.d \
./Src/SPI.d \
./Src/TIMER2.d \
./Src/USART2.d \
./Src/main.d \
./Src/syscalls.d \
./Src/sysmem.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F401RETx -DSTM32F4 -c -I../Inc -I"D:/MATERIALS/Embedded/Programs/03) STM32 Experiments/STM32 Header Files" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/ADC1.cyclo ./Src/ADC1.d ./Src/ADC1.o ./Src/ADC1.su ./Src/I2C.cyclo ./Src/I2C.d ./Src/I2C.o ./Src/I2C.su ./Src/LCD16X2.cyclo ./Src/LCD16X2.d ./Src/LCD16X2.o ./Src/LCD16X2.su ./Src/SPI.cyclo ./Src/SPI.d ./Src/SPI.o ./Src/SPI.su ./Src/TIMER2.cyclo ./Src/TIMER2.d ./Src/TIMER2.o ./Src/TIMER2.su ./Src/USART2.cyclo ./Src/USART2.d ./Src/USART2.o ./Src/USART2.su ./Src/main.cyclo ./Src/main.d ./Src/main.o ./Src/main.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su

.PHONY: clean-Src

