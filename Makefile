CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic

.PHONY: all test clean

all: membership_management

membership_management: main.c user_management.c user_management.h
	$(CC) $(CFLAGS) main.c user_management.c -o $@

tests/test_user_management: tests/test_user_management.c user_management.c user_management.h
	$(CC) $(CFLAGS) -I. tests/test_user_management.c user_management.c -o $@

test: tests/test_user_management
	./tests/test_user_management

clean:
	rm -f membership_management tests/test_user_management
