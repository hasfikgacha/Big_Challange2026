CC = gcc
CFLAGS = -Wall -Wextra -ansi -pedantic -O2
TARGET = big_challenge
SRCS = main.c parser.c sorter.c data.c binari.c menu.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c kata.h
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe hasil.bin

.PHONY: all run clean