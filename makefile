CC ?= cc
CFLAGS ?= -O2
override CFLAGS += -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion

.PHONY: all run test sanitize leakcheck clean

all: pointers_and_bubbles

pointers_and_bubbles: pointers_and_bubbles.o bubble_sort.o
	$(CC) $(CFLAGS) $^ -o $@

test_bubble_sort: tests/test_bubble_sort.o bubble_sort.o
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c bubble_sort.h
	$(CC) $(CFLAGS) -c $< -o $@

run: pointers_and_bubbles
	./pointers_and_bubbles

test: test_bubble_sort pointers_and_bubbles
	sh tests/test_program.sh
	./test_bubble_sort

# Runs the tests with checks for memory errors and undefined behavior
sanitize:
	$(CC) $(CFLAGS) -g -fsanitize=address,undefined -fno-sanitize-recover=all tests/test_bubble_sort.c bubble_sort.c -o test_sanitize
	./test_sanitize

# Needs Valgrind, which is available on Linux
leakcheck: test_bubble_sort pointers_and_bubbles
	valgrind --leak-check=full --error-exitcode=1 ./test_bubble_sort
	valgrind --leak-check=full --error-exitcode=1 ./pointers_and_bubbles

clean:
	rm -f *.o tests/*.o pointers_and_bubbles test_bubble_sort test_sanitize
