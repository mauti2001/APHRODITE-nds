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

include $(DEVKITARM)/gba_rules

# gba_rules supplies the compile/link pattern rules; declare the default target
# explicitly so make always builds the ROM rather than having no default goal.
all: $(TARGET).gba

clean:
	 rm -rf $(BUILD) $(TARGET).elf $(TARGET).gba $(OFILES)
