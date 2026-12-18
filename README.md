# Bubble Sort with Pointers

[![CI](https://github.com/gadatiaamaan/Pointers-Bubble-Sort/actions/workflows/ci.yml/badge.svg)](https://github.com/gadatiaamaan/Pointers-Bubble-Sort/actions/workflows/ci.yml)

A bubble sort in C11 that works on any type of data, like the standard library's `qsort`, with a program that shows every swap. It has no dependencies.

**The short version:** the [Overview](docs/OVERVIEW.md) covers what it does and how it's built, in two minutes.

```
$ ./pointers_and_bubbles 4 1 3 2
Before: 4 1 3 2

Pass 1
  [1 4] 3 2
  1 [3 4] 2
  1 3 [2 4]

Pass 2
  1 [2 3] 4

After:  1 2 3 4
4 swaps, 6 comparisons
```

The brackets mark the two items that were just swapped.

## Run it

You need `make` and a C11 compiler.

```sh
make run        # sort the sample numbers
make test       # run the tests
make sanitize   # run the tests with memory and undefined behavior checks
make leakcheck  # run the tests under Valgrind (Linux)
```

After `make`, you can sort your own items:

```sh
./pointers_and_bubbles 10 -5 3         # numbers
./pointers_and_bubbles -r 10 -5 3      # largest first
./pointers_and_bubbles -w pear fig     # words
```

## Use the sort

```c
#include "bubble_sort.h"

static int compare_ints(const void *left, const void *right) {
    const int a = *(const int *)left;
    const int b = *(const int *)right;
    return (a > b) - (a < b);
}

int numbers[] = {3, 1, 2};
bubble_sort(numbers, 3, sizeof *numbers, compare_ints, NULL, NULL);
```

The last two arguments are a function to call after each swap, and any data it needs. The program uses them to draw the steps.

## How it uses pointers

- **`void *`** accepts an array of any type. The sort is told how many bytes each item takes up.
- **`unsigned char *`** moves through the array in steps of that size, and swaps items byte by byte.
- **Function pointers** let the caller decide how items are compared, and what happens after a swap.
- **Pointers to pointers** sort words without copying them. Only the pointers change places.

## About bubble sort

It compares neighbors and swaps any that are in the wrong order, until none are left. It's easy to follow, but slow for large arrays: on average, the work grows with the square of the size.

This version remembers where the last swap was, because everything after it is already sorted. An array that's already in order takes just one pass. For real work, use `qsort`.

## Files

| File | Contents |
| --- | --- |
| `bubble_sort.h`, `bubble_sort.c` | The sort |
| `pointers_and_bubbles.c` | The program that shows each step |
| `tests/` | Tests for the sort, and for the program |
| `algorithm.txt` | The steps, in plain words |
