# Makefile for Automatic Backlight Control System Simulation

CC = gcc
CFLAGS = -Wall -I. -ICore/Inc -DSTM32L476xx
SRCS = Core/Src/main.c \
       Core/Src/sensor_sim.c \
       Core/Src/filter.c \
       Core/Src/brightness.c \
       Core/Src/uart_log.c
OBJS = $(SRCS:.c=.o)
TARGET = backlight_sim

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) -lm

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: all
	./$(TARGET)
