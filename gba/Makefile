# APHRODITE GBA - explicit devkitARM build rules
TARGET := APHRODITE
BUILD := build
SOURCES := source
DEVKITPRO ?= /opt/devkitpro
DEVKITARM ?= $(DEVKITPRO)/devkitARM
CC := $(DEVKITARM)/bin/arm-none-eabi-gcc
OBJCOPY := $(DEVKITARM)/bin/arm-none-eabi-objcopy

CFLAGS := -mcpu=arm7tdmi -mtune=arm7tdmi -mthumb -mthumb-interwork -O2 -Wall -Wextra -ffunction-sections -fdata-sections -I$(DEVKITPRO)/libgba/include
LDFLAGS := -mcpu=arm7tdmi -mtune=arm7tdmi -mthumb -mthumb-interwork -specs=gba.specs -Wl,--gc-sections -L$(DEVKITPRO)/libgba/lib
LIBS := -lgba -lm

OBJECTS := $(patsubst $(SOURCES)/%.c,$(BUILD)/%.o,$(wildcard $(SOURCES)/*.c))

.PHONY: all clean
all: $(TARGET).gba

$(TARGET).elf: $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)

$(TARGET).gba: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/%.o: $(SOURCES)/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD) $(TARGET).elf $(TARGET).gba
