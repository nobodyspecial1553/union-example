CC = gcc
CFLAGS = -g -Wall -Wextra -std=gnu89 -Wno-switch

SRC_FILES = $(wildcard *.c)
OBJ_FILES = $(SRC_FILES:.c=.o)

all: union-example

union-example: $(OBJ_FILES)
	$(CC) $(CFLAGS) -o $@ $^
	rm $(OBJ_FILES)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f union-example *.o
