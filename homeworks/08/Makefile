# Makefile
CC = gcc
#AS = as
ARCH = -mavx2 
#ASFLAGS = $(ARCH) -g 
CFLAGS = $(ARCH) -g -Wall -O2  
#CFLAGS = $(ARCH) -g -Wall -O2 -DDEBUG 
LDFLAGS = $(ARCH) 

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
TARGETS = $(SRCS:.c=.exe)

all:$(TARGETS)

%.exe:%.o
	$(CC) $(LDFLAGS) -o $@ $<

%.o:%.c
	$(CC) $(CFLAGS) -c $< -o $@

#%.o:%.s
#	$(AS) $(ASFLAGS) $< -o $@ 

clean:
	rm -f $(TARGETS) $(OBJS)

.PHONY: all clean
.SECONDARY: $(OBJS)
