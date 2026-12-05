CC = gcc
CFLAGS = -O3 -std=c99 -s
EFLAGS = -Wextra -Wall -Werror -pedantic-errors -Wcast-align

SRC_DIR = ../src
TARGET = ubox.o

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:.c=.o)

.PHONY: all clean

all: $(TARGET) ubox.h

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(EFLAGS) -r $(SRCS) -o $@

ubox.h: $(SRC_DIR)/ubox.h
	cp $< $@

clean:
	rm -f $(TARGET) ubox.h

