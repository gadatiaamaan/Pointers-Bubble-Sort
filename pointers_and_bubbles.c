#include "bubble_sort.h"

#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Not left - right, which overflows for numbers that are far apart */
static int compare_numbers(const void *left, const void *right) {
    const int a = *(const int *)left;
    const int b = *(const int *)right;
    return (a > b) - (a < b);
}

/* Each item is a pointer to a word, so these are pointers to pointers */
static int compare_words(const void *left, const void *right) {
    return strcmp(*(const char *const *)left, *(const char *const *)right);
}

static int compare_numbers_reversed(const void *left, const void *right) {
    return compare_numbers(right, left);
}

static int compare_words_reversed(const void *left, const void *right) {
    return compare_words(right, left);
}

typedef struct {
    const int *numbers; /* NULL when sorting words */
    const char *const *words;
    size_t count;
    size_t pass; /* The last one shown */
} Display;

/* Shows all of the items, with brackets around the two starting at marked */
static void print_items(const Display *display, size_t marked) {
    for (size_t i = 0; i < display->count; ++i) {
        printf("%s%s", i == 0 ? "" : " ", i == marked ? "[" : "");
        if (display->numbers != NULL) {
            printf("%d", display->numbers[i]);
        } else {
            printf("%s", display->words[i]);
        }
        if (i > 0 && i - 1 == marked) {
            printf("]");
        }
    }
    printf("\n");
}

static void print_swap(size_t pass, size_t index, void *context) {
    Display *const display = context;
    if (pass != display->pass) {
        printf("\nPass %zu\n", pass);
        display->pass = pass;
    }
    printf("  ");
    print_items(display, index);
}

static void print_count(size_t count, const char *name, const char *end) {
    printf("%zu %s%s%s", count, name, count == 1 ? "" : "s", end);
}

static bool parse_number(const char *text, int *number) {
    char *end = NULL;
    errno = 0;
    const long value = strtol(text, &end, 10);
    if (end == text || *end != '\0' || errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return false;
    }
    *number = (int)value;
    return true;
}

static void sort_and_show(void *items, size_t size, CompareFunction compare, Display *display) {
    const size_t nothing = display->count;
    printf("Before: ");
    print_items(display, nothing);
    const SortStats stats = bubble_sort(items, display->count, size, compare, print_swap, display);
    printf("%sAfter:  ", stats.swaps == 0 ? "" : "\n");
    print_items(display, nothing);
    print_count(stats.swaps, "swap", ", ");
    print_count(stats.comparisons, "comparison", "\n");
}

static int sort_numbers(char *const *texts, size_t count, bool reversed) {
    int *const numbers = malloc(count * sizeof *numbers);
    if (numbers == NULL) {
        fprintf(stderr, "Out of memory\n");
        return EXIT_FAILURE;
    }
    for (size_t i = 0; i < count; ++i) {
        if (!parse_number(texts[i], &numbers[i])) {
            fprintf(stderr, "%s isn't a whole number from %d to %d. To sort words, start with -w.\n", texts[i], INT_MIN,
                    INT_MAX);
            free(numbers);
            return EXIT_FAILURE;
        }
    }
    Display display = {numbers, NULL, count, 0};
    sort_and_show(numbers, sizeof *numbers, reversed ? compare_numbers_reversed : compare_numbers, &display);
    free(numbers);
    return EXIT_SUCCESS;
}

/* Only the pointers are sorted. The words themselves stay where they are. */
static int sort_words(char **words, size_t count, bool reversed) {
    Display display = {NULL, (const char *const *)words, count, 0};
    sort_and_show(words, sizeof *words, reversed ? compare_words_reversed : compare_words, &display);
    return EXIT_SUCCESS;
}

int main(int argc, char *argv[]) {
    static char *sample[] = {"7", "3", "9", "4", "6", "1", "2", "8", "5"};
    bool has_words = false;
    bool is_reversed = false;

    char **items = argv + (argc > 0 ? 1 : 0);
    char **const end = argv + argc;
    for (; items != end && (strcmp(*items, "-w") == 0 || strcmp(*items, "-r") == 0); ++items) {
        if ((*items)[1] == 'w') {
            has_words = true;
        } else {
            is_reversed = true;
        }
    }
    size_t count = (size_t)(end - items);
    if (count == 0) {
        if (has_words) {
            fprintf(stderr, "Usage: %s [-r] [numbers]\n       %s -w [-r] words\n", argv[0], argv[0]);
            return EXIT_FAILURE;
        }
        items = sample;
        count = sizeof sample / sizeof *sample;
    }
    return has_words ? sort_words(items, count, is_reversed) : sort_numbers(items, count, is_reversed);
}
