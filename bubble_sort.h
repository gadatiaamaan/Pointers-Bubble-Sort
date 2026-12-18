#ifndef BUBBLE_SORT_H
#define BUBBLE_SORT_H

#include <stddef.h>

/*
 * Compares two items, given pointers to them. Returns a negative number if the
 * first goes before the second, a positive number if it goes after, and 0 if
 * the order doesn't matter. This is the same as for qsort.
 */
typedef int (*CompareFunction)(const void *left, const void *right);

/*
 * Called after each swap. The items at index and index + 1 have just changed
 * places. Passes are counted from 1. The context is whatever was given to
 * bubble_sort.
 */
typedef void (*SwapFunction)(size_t pass, size_t index, void *context);

typedef struct {
    size_t passes;
    size_t comparisons;
    size_t swaps;
} SortStats;

/*
 * Sorts an array of any type. Equal items keep their order.
 *
 * items    the first item
 * count    the number of items
 * size     the size of one item in bytes
 * on_swap  can be NULL
 */
SortStats bubble_sort(void *items, size_t count, size_t size, CompareFunction compare, SwapFunction on_swap,
                      void *context);

#endif
