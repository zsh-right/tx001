################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include src/subdir.mk
-include gcc_startup/subdir.mk
-include firmware/gd32f3x0_hal_peripheral/Source/subdir.mk
-include firmware/cmsis/src/subdir.mk
ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := boat2
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH_HEX += \
boat2.hex \

SECONDARY_FLASH_BIN += \
boat2.bin \

SECONDARY_LIST += \
boat2.lst \

SECONDARY_SIZE += \
boat2.siz \


# All Target
all: main-build

# Main-build Target
main-build: boat2.elf secondary-outputs

# Tool invocations
boat2.elf: $(OBJS) $(USER_OBJS) E:\GD32EmbeddedBuilder_v1.5.6_Rel\GD32EmbeddedBuilder\workspace\boat2\ldscripts\gd32f3x0_flash.ld makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Building target: $@'
	@echo 'Invoking: GD ARM MCU Linker'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -O0 -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g3  -T gd32f3x0_flash.ld -Xlinker --gc-sections -L"../ldscripts" -Wl,-Map,"boat2.map" --specs=nano.specs --specs=nosys.specs -o "boat2.elf" @"objects.list" $(USER_OBJS) $(LIBS)
	@echo 'Finished building target: $@'
	@echo ' '

boat2.hex: boat2.elf makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: GD ARM MCU Flash Image(Hex)'
	arm-none-eabi-objcopy -O ihex  "boat2.elf"  "boat2.hex"
	@echo 'Finished building: $@'
	@echo ' '

boat2.bin: boat2.elf makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: GD ARM MCU Flash Image(Bin)'
	arm-none-eabi-objcopy -O binary  "boat2.elf"  "boat2.bin"
	@echo 'Finished building: $@'
	@echo ' '

boat2.lst: boat2.elf makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: GD ARM MCU Listing'
	arm-none-eabi-objdump --source --all-headers --demangle --line-numbers --wide "boat2.elf" > "boat2.lst"
	@echo 'Finished building: $@'
	@echo ' '

boat2.siz: boat2.elf makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: GD ARM MCU Print Size'
	arm-none-eabi-size --format=berkeley "boat2.elf"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) boat2.bin boat2.elf boat2.hex boat2.lst boat2.siz
	-@echo ' '

secondary-outputs: $(SECONDARY_FLASH_HEX) $(SECONDARY_FLASH_BIN) $(SECONDARY_LIST) $(SECONDARY_SIZE)

.PHONY: all clean dependents main-build

-include ../makefile.targets
