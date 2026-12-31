# APHRODITE GBA - devkitPro/devkitARM
.PHONY: all clean
TARGET := APHRODITE
BUILD := build
SOURCES := source
DATA :=
GRAPHICS :=
INCLUDES :=
LIBS := -lgba
CFILES := $(notdir $(wildcard $(SOURCES)/*.c))
OFILES := $(CFILES:.c=.o)
VPATH := $(foreach dir,$(SOURCES),$(CURDIR)/$(dir))

ifeq ($(strip $(DEVKITARM)),)
$(error DEVKITARM is not set; use the devkitpro/devkitarm container)
endif

LD := $(DEVKITARM)/bin/arm-none-eabi-gcc
include $(DEVKITARM)/gba_rules

all: $(TARGET).gba

clean:
	rm -rf $(BUILD) $(TARGET).elf $(TARGET).gba $(OFILES)
