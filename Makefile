TARGET = boat2
MCU = cortex-m4
ARCH = arm-none-eabi

CC = $(ARCH)-gcc
LD = $(ARCH)-ld
OBJCOPY = $(ARCH)-objcopy
SIZE = $(ARCH)-size

CFLAGS = -mcpu=$(MCU) -mthumb -fno-common -ffunction-sections -fdata-sections -Os -Wall -Wstrict-prototypes -Winline -DGD32F330
CFLAGS += -I./inc -I./firmware/cmsis/inc -I./firmware/gd32f3x0_hal_peripheral/Include

LDFLAGS = -T./ldscripts/gd32f3x0_flash.ld -Wl,--gc-sections -Wl,-Map=$(TARGET).map

SRCS = src/main.c \
       src/gd32f3x0_hal_init.c \
       src/gd32f3x0_hal_it.c \
       src/mpu6050.c \
       firmware/cmsis/src/system_gd32f3x0.c \
       firmware/cmsis/src/syscalls.c \
       firmware/gd32f3x0_hal_peripheral/Source/gd32f3x0_hal_adc.c \
       firmware/gd32f3x0_hal_peripheral/Source/gd32f3x0_hal_exti.c \
       firmware/gd32f3x0_hal_peripheral/Source/gd32f3x0_hal_fwdgt.c \
       firmware/gd32f3x0_hal_peripheral/Source/gd32f3x0_hal_gpio.c \
       firmware/gd32f3x0_hal_peripheral/Source/gd32f3x0_hal_i2c.c \
       firmware/gd32f3x0_hal_peripheral/Source/gd32f3x0_hal_nvic.c \
       firmware/gd32f3x0_hal_peripheral/Source/gd32f3x0_hal_pmu.c \
       firmware/gd32f3x0_hal_peripheral/Source/gd32f3x0_hal_rcu.c \
       firmware/gd32f3x0_hal_peripheral/Source/gd32f3x0_hal_spi.c \
       firmware/gd32f3x0_hal_peripheral/Source/gd32f3x0_hal_sys.c \
       firmware/gd32f3x0_hal_peripheral/Source/gd32f3x0_hal_timer.c \
       firmware/gd32f3x0_hal_peripheral/Source/gd32f3x0_hal_usrt.c

OBJS = $(SRCS:.c=.o)

all: $(TARGET).hex

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS) gcc_startup/startup_gd32f3x0.o
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@
	$(SIZE) $<

clean:
	rm -f $(OBJS) $(TARGET).elf $(TARGET).hex $(TARGET).map gcc_startup/startup_gd32f3x0.o

.PHONY: all clean