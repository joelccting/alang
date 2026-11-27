# Makefile
CC = arm-none-eabi-gcc
CFLAGS = -g -Wall -O0 
LDFLAGS = -g 
# ENDIAN = -mbe32

SRCS = $(wildcard *.s *.c)
OBJS = $(patsubst %.c,%.o,$(SRCS:.s=.o))

TARGET = hw6.exe

all:$(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

%.o:%.c
	$(CC) $(CFLAGS) -c -o $@ $<

%.o:%.s
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean
