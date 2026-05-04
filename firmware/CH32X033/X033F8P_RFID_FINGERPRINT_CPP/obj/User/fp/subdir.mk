################################################################################
# MRS Version: 2.3.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../User/fp/Adafruit_Fingerprint.cpp \
../User/fp/fp_custom.cpp 

CPP_DEPS += \
./User/fp/Adafruit_Fingerprint.d \
./User/fp/fp_custom.d 

OBJS += \
./User/fp/Adafruit_Fingerprint.o \
./User/fp/fp_custom.o 

DIR_OBJS += \
./User/fp/*.o \

DIR_DEPS += \
./User/fp/*.d \

DIR_EXPANDS += \
./User/fp/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
User/fp/%.o: ../User/fp/%.cpp
	@	riscv-none-embed-g++ -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -O0 -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g3 -I"y:/WI/CH32/X033/F8P6/X033F8P_RFID_FINGERPRINT_CPP/User" -isystem"y:/WI/CH32/X033/F8P6/X033F8P_RFID_FINGERPRINT_CPP/User" -std=gnu++11 -fabi-version=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

