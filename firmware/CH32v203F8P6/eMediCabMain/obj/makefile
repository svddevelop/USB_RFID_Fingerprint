################################################################################
# MRS Version: 1.9.2
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include User/uart2/subdir.mk
-include User/stm32wrap/subdir.mk
-include User/rfid/subdir.mk
-include User/as608/subdir.mk
-include User/arduino/subdir.mk
-include User/USB/subdir.mk
-include User/subdir.mk
-include Startup/subdir.mk
-include Peripheral/src/subdir.mk
-include Debug/subdir.mk
-include Core/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(ASM_UPPER_DEPS)),)
-include $(ASM_UPPER_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
eMediCabMain.hex \

SECONDARY_LIST += \
eMediCabMain.lst \

SECONDARY_SIZE += \
eMediCabMain.siz \


# All Target
all: eMediCabMain.elf secondary-outputs

# Tool invocations
eMediCabMain.elf: $(OBJS) $(USER_OBJS)
	@	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized  -g -T "Y:\WI\CH32\V203\F6P6\eMediCabMain\Ld\Link.ld" -nostartfiles -Xlinker --gc-sections -Wl,-Map,"eMediCabMain.map" --specs=nano.specs --specs=nosys.specs -o "eMediCabMain.elf" $(OBJS) $(USER_OBJS) $(LIBS)
	@	@
eMediCabMain.hex: eMediCabMain.elf
	@	riscv-none-embed-objcopy -O ihex "eMediCabMain.elf"  "eMediCabMain.hex"
	@	@
eMediCabMain.lst: eMediCabMain.elf
	@	riscv-none-embed-objdump --all-headers --demangle --disassemble -M xw "eMediCabMain.elf" > "eMediCabMain.lst"
	@	@
eMediCabMain.siz: eMediCabMain.elf
	@	riscv-none-embed-size --format=berkeley "eMediCabMain.elf"
	@	@
# Other Targets
clean:
	-$(RM) $(ASM_UPPER_DEPS)$(OBJS)$(SECONDARY_FLASH)$(SECONDARY_LIST)$(SECONDARY_SIZE)$(ASM_DEPS)$(S_DEPS)$(S_UPPER_DEPS)$(C_DEPS) eMediCabMain.elf
	-@
secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_LIST) $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets
