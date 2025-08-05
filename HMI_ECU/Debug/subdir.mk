################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../gpio.c \
../hmi_ecu.c \
../hmi_ecu_app_control.c \
../keypad.c \
../lcd.c \
../timer.c \
../uart.c 

OBJS += \
./gpio.o \
./hmi_ecu.o \
./hmi_ecu_app_control.o \
./keypad.o \
./lcd.o \
./timer.o \
./uart.o 

C_DEPS += \
./gpio.d \
./hmi_ecu.d \
./hmi_ecu_app_control.d \
./keypad.d \
./lcd.d \
./timer.d \
./uart.d 


# Each subdirectory must supply rules for building sources it contributes
%.o: ../%.c subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: AVR Compiler'
	avr-gcc -Wall -g2 -gstabs -O0 -fpack-struct -fshort-enums -ffunction-sections -fdata-sections -std=gnu99 -funsigned-char -funsigned-bitfields -mmcu=atmega32 -DF_CPU=8000000UL -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


