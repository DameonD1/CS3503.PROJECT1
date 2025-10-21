CC=gcc
CFLAGS=-std=c11 -O2 -Wall -Wextra -pedantic
LDFLAGS=

OBJS=bitops.o checkers.o main.o

all: checkers

checkers: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) checkers

.PHONY: all clean
