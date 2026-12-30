ifneq ($(strip $(DEVKITPRO)),)
include $(DEVKITPRO)/libnds/nds_rules
else
$(error DEVKITPRO non configurato: installa devkitPro/devkitARM/libnds)
endif
TARGET := APHRODITE
BUILD := build
SOURCES := source
CFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
OFILES := $(CFILES:.c=.o)
CFLAGS := -g -Wall -O2 -ffunction-sections -fdata-sections
LDFLAGS := -specs=ds_arm9.specs -g $(ARCH) -Wl,-Map,$(TARGET).map
.PHONY: all clean
all: $(TARGET).nds
%.o: $(SOURCES)/%.c
	$(CC) $(CFLAGS) -c $< -o $@
$(TARGET).elf: $(OFILES)
	$(CC) $(LDFLAGS) $(OFILES) $(LIBS) -o $@
$(TARGET).nds: $(TARGET).elf
	ndstool -c $@ -9 $(TARGET).elf
clean:
	rm -f *.o *.elf *.nds *.map
