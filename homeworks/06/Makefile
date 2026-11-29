# Makefile
ARCH = armv4t
CC = arm-none-eabi-gcc
AS = arm-none-eabi-as
ASFLAGS = -march=$(ARCH) -g 
CFLAGS = -march=$(ARCH) -g -Wall -O0 -mapcs-frame
#CFLAGS = -g -Wall -O0 -fno-omit-frame-pointer -c
LDFLAGS = -march=$(ARCH) 
# ENDIAN = -mbe32

SRCS = $(wildcard *.s *.c)
OBJS = $(patsubst %.c,%.o,$(SRCS:.s=.o))

.SUFFIXES:
	.SUFFIXES: .c .s .o

TARGET = hw6.exe

all:$(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $(OBJS)

%.o:%.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o:%.s
	$(AS) $(ASFLAGS) $< -o $@ 

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean
