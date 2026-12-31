# APHRODITE GBA build (devkitPro devkitARM + libgba)
.PHONY: all clean
TARGET := APHRODITE
BUILD := build
SOURCES := source
INCLUDES :=
LIBS := -lgba
CFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
OFILES := $(CFILES:.c=.o)
VPATH := $(SOURCES)
ifeq ($(strip $(DEVKITARM)),)
$(error "Please set DEVKITARM in your environment. Install devkitPro/devkitARM first.")
endif
include $(DEVKITARM)/gba_rules
