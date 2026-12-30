ifneq ($(strip $(DEVKITARM)),)
include $(DEVKITARM)/ds_rules
else
$(error DEVKITARM non configurato: verifica l'installazione di devkitARM)
endif

TARGET := APHRODITE
BUILD := build
SOURCES := .
CFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
OFILES := $(CFILES:.c=.o)

# libnds 2.x usa anche Calico: aggiungi la sua directory al linker.
CFLAGS += -I$(DEVKITPRO)/libnds/include
LDFLAGS += -L$(DEVKITPRO)/calico/lib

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
