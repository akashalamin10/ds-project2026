CC = gcc
CFLAGS = -Wall -Wextra -O2 -Isrc -Ivendor
LDFLAGS = -lpthread -lm -lcurl
TARGET = sms_server

SRCS = $(shell find src -name '*.c') vendor/cJSON.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
