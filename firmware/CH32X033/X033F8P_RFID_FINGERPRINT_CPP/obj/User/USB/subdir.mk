################################################################################
# MRS Version: 2.3.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User/USB/usb_cdc.c \
../User/USB/usb_descr.c \
../User/USB/usb_handler.c 

C_DEPS += \
./User/USB/usb_cdc.d \
./User/USB/usb_descr.d \
./User/USB/usb_handler.d 

OBJS += \
./User/USB/usb_cdc.o \
./User/USB/usb_descr.o \
./User/USB/usb_handler.o 

DIR_OBJS += \
./User/USB/*.o \

DIR_DEPS += \
./User/USB/*.d \

DIR_EXPANDS += \
./User/USB/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
User/USB/%.o: ../User/USB/%.c
	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -O0 -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g3 -I"y:/WI/CH32/X033/F8P6/X033F8P_RFID_FINGERPRINT_CPP/User" -isystem"y:/WI/CH32/X033/F8P6/X033F8P_RFID_FINGERPRINT_CPP/User" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

