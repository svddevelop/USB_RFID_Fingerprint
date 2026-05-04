################################################################################
# MRS Version: 1.9.2
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User/arduino/Arduino_gpio.c \
../User/arduino/Arduino_spi.c \
../User/arduino/Arduino_wrapper.c \
../User/arduino/spi.c 

OBJS += \
./User/arduino/Arduino_gpio.o \
./User/arduino/Arduino_spi.o \
./User/arduino/Arduino_wrapper.o \
./User/arduino/spi.o 

C_DEPS += \
./User/arduino/Arduino_gpio.d \
./User/arduino/Arduino_spi.d \
./User/arduino/Arduino_wrapper.d \
./User/arduino/spi.d 


# Each subdirectory must supply rules for building sources it contributes
User/arduino/%.o: ../User/arduino/%.c
	@	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized  -g -DDEBUG=2 -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\Debug" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\Core" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\Peripheral\inc" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\USB" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\arduino" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\as608" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\rfid" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\uart2" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\stm32wrap" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@	@

