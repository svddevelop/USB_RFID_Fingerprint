################################################################################
# MRS Version: 2.3.0
# Automatically-generated file. Do not edit!
################################################################################
-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include User/uart/subdir.mk
-include User/spi/subdir.mk
-include User/rfid/subdir.mk
-include User/fp/subdir.mk
-include User/cmd/subdir.mk
-include User/USB/subdir.mk
-include User/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(ASM_UPPER_DEPS)),)
-include $(ASM_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
ifneq ($(strip $(C_UPPER_DEPS)),)
-include $(C_UPPER_DEPS)
endif
ifneq ($(strip $(CC_DEPS)),)
-include $(CC_DEPS)
endif
ifneq ($(strip $(C++_DEPS)),)
-include $(C++_DEPS)
endif
ifneq ($(strip $(CXX_DEPS)),)
-include $(CXX_DEPS)
endif
ifneq ($(strip $(CPP_DEPS)),)
-include $(CPP_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
X033F8P_RFID_FINGERPRINT_CPP.hex \

SECONDARY_LIST += \
X033F8P_RFID_FINGERPRINT_CPP.lst \

SECONDARY_SIZE += \
X033F8P_RFID_FINGERPRINT_CPP.siz \


# All Target
all: 
	$(MAKE) --no-print-directory main-build 

main-build: X033F8P_RFID_FINGERPRINT_CPP.elf secondary-outputs

# Tool invocations
X033F8P_RFID_FINGERPRINT_CPP.elf: $(OBJS) $(USER_OBJS_ESCAPE)
	@	riscv-none-embed-g++ -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -O0 -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g3 -T "y:/WI/CH32/X033/F8P6/X033F8P_RFID_FINGERPRINT_CPP/Ld/Link.ld" -nostartfiles -Xlinker --gc-sections -Wl,-Map,"X033F8P_RFID_FINGERPRINT_CPP.map" --specs=nano.specs --specs=nosys.specs -o "X033F8P_RFID_FINGERPRINT_CPP.elf" $(OBJS) $(LIBS)
X033F8P_RFID_FINGERPRINT_CPP.hex: X033F8P_RFID_FINGERPRINT_CPP.elf
	@	riscv-none-embed-objcopy -O ihex "X033F8P_RFID_FINGERPRINT_CPP.elf" "X033F8P_RFID_FINGERPRINT_CPP.hex"
X033F8P_RFID_FINGERPRINT_CPP.lst: X033F8P_RFID_FINGERPRINT_CPP.elf
	@	riscv-none-embed-objdump --all-headers --demangle --disassemble -M xw "X033F8P_RFID_FINGERPRINT_CPP.elf" > "X033F8P_RFID_FINGERPRINT_CPP.lst"
X033F8P_RFID_FINGERPRINT_CPP.siz: X033F8P_RFID_FINGERPRINT_CPP.elf
	riscv-none-embed-size --format=berkeley "X033F8P_RFID_FINGERPRINT_CPP.elf"

# Other Targets
clean:
	-$(RM) $(DIR_OBJS) $(SECONDARY_FLASH)$(SECONDARY_LIST)$(SECONDARY_SIZE) X033F8P_RFID_FINGERPRINT_CPP.elf
	-$(RM) $(DIR_EXPANDS) $(CALLGRAPH_DOT)
	-$(RM) $(DIR_DEPS)
secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_LIST) $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets