#include "bubble_sort.h"

/* Swaps two items one byte at a time, which works for any type */
static void swap_items(unsigned char *left, unsigned char *right, size_t size) {
    for (const unsigned char *end = left + size; left != end; ++left, ++right) {
        const unsigned char byte = *left;
        *left = *right;
        *right = byte;
    }
}

SortStats bubble_sort(void *items, size_t count, size_t size, CompareFunction compare, SwapFunction on_swap,
                      void *context) {
    SortStats stats = {0, 0, 0};
    /* The compiler can't step through a void pointer, because it doesn't know
       how big the items are. A byte pointer can move by any number of bytes. */
    unsigned char *const first = items;
    size_t unsorted = count;

    while (unsorted > 1) {
        ++stats.passes;
        size_t last_swap = 0;
        unsigned char *item = first;
        for (size_t i = 0; i + 1 < unsorted; ++i, item += size) {
            ++stats.comparisons;
            if (compare(item, item + size) > 0) {
                swap_items(item, item + size, size);
                ++stats.swaps;
                last_swap = i + 1;
                if (on_swap != NULL) {
                    on_swap(stats.passes, i, context);
                }
            }
        }
        /* Everything after the last swap is already in its final place. If
           there were no swaps, this ends the sort. */
        unsorted = last_swap;
    }
    return stats;
}
