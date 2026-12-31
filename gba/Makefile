# APHRODITE GBA - devkitPro/devkitARM
.PHONY: all clean
TARGET := APHRODITE
BUILD := build
SOURCES := source
DATA :=
GRAPHICS :=
INCLUDES :=
LIBS := -lgba
CFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
OFILES := $(CFILES:.c=.o)
VPATH := $(SOURCES)

ifeq ($(strip $(DEVKITARM)),)
$(error DEVKITARM is not set; use the devkitpro/devkitarm container)
endif

# GNU make defines LD=ld by default; override it so gba_rules links
# through the ARM GCC driver, which supplies the GBA linker specs.
LD := $(DEVKITARM)/bin/arm-none-eabi-gcc

include $(DEVKITARM)/gba_rules

all: $(TARGET).gba

clean:
	rm -rf $(BUILD) $(TARGET).elf $(TARGET).gba $(OFILES)
