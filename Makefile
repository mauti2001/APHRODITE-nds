# BlocksDS ARM9 project Makefile (based on the official rom_arm9_only template)
export BLOCKSDS ?= /opt/blocksds/core
export BLOCKSDSEXT ?= /opt/blocksds/external
export WONDERFUL_TOOLCHAIN ?= /opt/wonderful
ARM_NONE_EABI_PATH ?= $(WONDERFUL_TOOLCHAIN)/toolchain/gcc-arm-none-eabi/bin/
ifeq ($(wildcard $(ARM_NONE_EABI_PATH)arm-none-eabi-gcc),)
ARM_NONE_EABI_PATH := $(shell dirname $(command -v arm-none-eabi-gcc))/
endif

NAME := APHRODITE
GAME_TITLE := APHRODITE
GAME_SUBTITLE := Il segreto delle origini
GAME_AUTHOR := APHRODITE Studio
COMPDB := 0
SOURCEDIRS := source
INCLUDEDIRS :=
GFXDIRS :=
BINDIRS :=
AUDIODIRS :=
NITROFSDIR :=
ARM7ELF := $(BLOCKSDS)/sys/arm7/main_core/arm7_maxmod.elf
LIBS := -lnds9
LIBDIRS := $(BLOCKSDS)/libs/libnds
BUILDDIR := build/$(NAME)
ELF := build/$(NAME).elf
DUMP := build/$(NAME).dump
MAP := build/$(NAME).map
ROM := $(NAME).nds
SOUNDBANKINFODIR := $(BUILDDIR)/maxmod
SOUNDBANKDIR := $(BUILDDIR)/maxmod
MMUTIL_FLAGS :=
PREFIX := $(ARM_NONE_EABI_PATH)arm-none-eabi-
CC := $(PREFIX)gcc
LD := $(PREFIX)gcc
OBJDUMP := $(PREFIX)objdump
MKDIR := mkdir
RM := rm -rf
V ?= @
DEFINES := -D__NDS__ -D__BLOCKSDS__ -DARM9
ARCH := -mthumb -mcpu=arm946e-s+nofp
SPECS := $(BLOCKSDS)/sys/crts/ds_arm9.specs
WARNFLAGS := -Wall
INCLUDEFLAGS := $(foreach path,$(LIBDIRS),-I$(path)/include)
LIBDIRSFLAGS := $(foreach path,$(LIBDIRS),-L$(path)/lib)
CFLAGS := $(WARNFLAGS) $(INCLUDEFLAGS) $(DEFINES) $(ARCH) -O2 -ffunction-sections -fdata-sections -specs=$(SPECS)
LDFLAGS := $(ARCH) $(LIBDIRSFLAGS) $(DEFINES) -Wl,--start-group $(LIBS) -Wl,--end-group -specs=$(SPECS)
SOURCES_C := $(shell find -L $(SOURCEDIRS) -name "*.c")
OBJS_SOURCES := $(addsuffix .o,$(addprefix $(BUILDDIR)/,$(SOURCES_C)))
DEPS := $(OBJS_SOURCES:.o=.d)
.PHONY: all clean
all: $(ROM)
$(ROM): $(ELF)
	$(V)$(BLOCKSDS)/tools/ndstool/ndstool -c $@ -7 $(ARM7ELF) -9 $(ELF) "$(GAME_TITLE);$(GAME_SUBTITLE);$(GAME_AUTHOR)"
$(ELF): $(OBJS_SOURCES)
	@mkdir -p $(@D)
	$(V)$(LD) -o $@ $(OBJS_SOURCES) $(LDFLAGS)
$(BUILDDIR)/%.c.o: %.c
	@mkdir -p $(@D)
	$(V)$(CC) $(CFLAGS) -MMD -MP -c -o $@ $<
clean:
	$(V)$(RM) $(ROM) $(DUMP) build
-include $(DEPS)
