################################################################################
# MRS Version: 2.3.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User/system.c 

C_DEPS += \
./User/system.d 

CPP_SRCS += \
../User/main.cpp 

CPP_DEPS += \
./User/main.d 

OBJS += \
./User/main.o \
./User/system.o 

DIR_OBJS += \
./User/*.o \

DIR_DEPS += \
./User/*.d \

DIR_EXPANDS += \
./User/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
User/%.o: ../User/%.c
	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -O0 -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g3 -I"y:/WI/CH32/X033/F8P6/X033F8P_RFID_FINGERPRINT_CPP/User" -isystem"y:/WI/CH32/X033/F8P6/X033F8P_RFID_FINGERPRINT_CPP/User" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

User/%.o: ../User/%.cpp
	@	riscv-none-embed-g++ -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -O0 -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g3 -I"y:/WI/CH32/X033/F8P6/X033F8P_RFID_FINGERPRINT_CPP/User" -isystem"y:/WI/CH32/X033/F8P6/X033F8P_RFID_FINGERPRINT_CPP/User" -std=gnu++11 -fabi-version=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

