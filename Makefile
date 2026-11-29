TARGET      := cronache_sigillo
SOURCES     := source
INCLUDES    := include

DEVKITPRO   ?= /opt/devkitpro
DEVKITARM   ?= $(DEVKITPRO)/devkitARM
LIBTONC     ?= $(DEVKITPRO)/libtonc

CC          := $(DEVKITARM)/bin/arm-none-eabi-gcc
OBJCOPY     := $(DEVKITARM)/bin/arm-none-eabi-objcopy
GBAFIX      := $(DEVKITPRO)/tools/bin/gbafix

ARCH        := -mthumb -mthumb-interwork -mcpu=arm7tdmi
CFLAGS      := $(ARCH) -O2 -Wall -I$(INCLUDES) -I$(LIBTONC)/include
LDFLAGS     := $(ARCH) -L$(LIBTONC)/lib -ltonc -lm -specs=gba.specs

CFILES      := $(wildcard $(SOURCES)/*.c)
OFILES      := $(CFILES:.c=.o)

.PHONY: all clean

all: $(TARGET).gba

$(TARGET).gba: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@
	$(GBAFIX) $@

$(TARGET).elf: $(OFILES)
	$(CC) $(OFILES) $(LDFLAGS) -o $@

$(SOURCES)/%.o: $(SOURCES)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OFILES) $(TARGET).elf $(TARGET).gba
