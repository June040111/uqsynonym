CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c99 -g

SRCS = uqsynonym.c fileio.c match.c validate.c
OBJS = $(SRCS:.c=.o)

.PHONY: all clean
all: uqsynonym

uqsynonym: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@

%.o: %.c uqsynonym.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f uqsynonym *.o
