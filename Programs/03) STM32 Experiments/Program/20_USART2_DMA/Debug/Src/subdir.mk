################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/ADC1.c \
../Src/EXTI.c \
../Src/SYSTICK.c \
../Src/TIMER.c \
../Src/USART2.c \
../Src/main.c \
../Src/syscalls.c \
../Src/sysmem.c 

OBJS += \
./Src/ADC1.o \
./Src/EXTI.o \
./Src/SYSTICK.o \
./Src/TIMER.o \
./Src/USART2.o \
./Src/main.o \
./Src/syscalls.o \
./Src/sysmem.o 

C_DEPS += \
./Src/ADC1.d \
./Src/EXTI.d \
./Src/SYSTICK.d \
./Src/TIMER.d \
./Src/USART2.d \
./Src/main.d \
./Src/syscalls.d \
./Src/sysmem.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F446RETx -c -I../Inc -I"D:/Installed Software/STM32CubeIDE_1.10.1/Saved Program/Header_Files/CMSIS/Device/ST/STM32F4xx/Include" -I"D:/Installed Software/STM32CubeIDE_1.10.1/Saved Program/Header_Files/CMSIS/Include" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/ADC1.cyclo ./Src/ADC1.d ./Src/ADC1.o ./Src/ADC1.su ./Src/EXTI.cyclo ./Src/EXTI.d ./Src/EXTI.o ./Src/EXTI.su ./Src/SYSTICK.cyclo ./Src/SYSTICK.d ./Src/SYSTICK.o ./Src/SYSTICK.su ./Src/TIMER.cyclo ./Src/TIMER.d ./Src/TIMER.o ./Src/TIMER.su ./Src/USART2.cyclo ./Src/USART2.d ./Src/USART2.o ./Src/USART2.su ./Src/main.cyclo ./Src/main.d ./Src/main.o ./Src/main.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su

.PHONY: clean-Src

