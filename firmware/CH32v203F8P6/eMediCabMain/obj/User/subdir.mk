################################################################################
# MRS Version: 1.9.2
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User/ch32v20x_it.c \
../User/main.c \
../User/system_ch32v20x.c 

OBJS += \
./User/ch32v20x_it.o \
./User/main.o \
./User/system_ch32v20x.o 

C_DEPS += \
./User/ch32v20x_it.d \
./User/main.d \
./User/system_ch32v20x.d 


# Each subdirectory must supply rules for building sources it contributes
User/%.o: ../User/%.c
	@	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized  -g -DDEBUG=2 -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\Debug" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\Core" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\Peripheral\inc" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\USB" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\arduino" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\as608" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\rfid" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\uart2" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\stm32wrap" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@	@

