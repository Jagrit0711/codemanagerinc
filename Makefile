CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
SAN_FLAGS = -g -fsanitize=address,undefined

SRCS = main.c functions.c
TARGET = mygit

.PHONY: all sanitize clean

all: $(TARGET)

$(TARGET): $(SRCS) functions.h
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

sanitize: $(SRCS) functions.h
	$(CC) $(CFLAGS) $(SAN_FLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -rf $(TARGET) $(TARGET).dSYM *.o
