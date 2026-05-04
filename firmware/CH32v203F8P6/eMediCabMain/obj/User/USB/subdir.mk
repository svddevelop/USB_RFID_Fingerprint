################################################################################
# MRS Version: 1.9.2
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User/USB/hw_config.c \
../User/USB/usb_core.c \
../User/USB/usb_desc.c \
../User/USB/usb_endp.c \
../User/USB/usb_init.c \
../User/USB/usb_int.c \
../User/USB/usb_istr.c \
../User/USB/usb_mem.c \
../User/USB/usb_prop.c \
../User/USB/usb_pwr.c \
../User/USB/usb_regs.c \
../User/USB/usb_serial.c \
../User/USB/usb_sil.c 

OBJS += \
./User/USB/hw_config.o \
./User/USB/usb_core.o \
./User/USB/usb_desc.o \
./User/USB/usb_endp.o \
./User/USB/usb_init.o \
./User/USB/usb_int.o \
./User/USB/usb_istr.o \
./User/USB/usb_mem.o \
./User/USB/usb_prop.o \
./User/USB/usb_pwr.o \
./User/USB/usb_regs.o \
./User/USB/usb_serial.o \
./User/USB/usb_sil.o 

C_DEPS += \
./User/USB/hw_config.d \
./User/USB/usb_core.d \
./User/USB/usb_desc.d \
./User/USB/usb_endp.d \
./User/USB/usb_init.d \
./User/USB/usb_int.d \
./User/USB/usb_istr.d \
./User/USB/usb_mem.d \
./User/USB/usb_prop.d \
./User/USB/usb_pwr.d \
./User/USB/usb_regs.d \
./User/USB/usb_serial.d \
./User/USB/usb_sil.d 


# Each subdirectory must supply rules for building sources it contributes
User/USB/%.o: ../User/USB/%.c
	@	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized  -g -DDEBUG=2 -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\Debug" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\Core" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\Peripheral\inc" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\USB" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\arduino" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\as608" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\rfid" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\uart2" -I"Y:\WI\CH32\V203\F6P6\eMediCabMain\User\stm32wrap" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@	@

