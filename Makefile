CC = gcc
CFLAGS = -Wall -Wextra -O2

all: ccl

ccl: ccl.c
	$(CC) $(CFLAGS) ccl.c -o ccl

clean:
	rm -f ccl output.txt output.ppm

.PHONY: all clean
