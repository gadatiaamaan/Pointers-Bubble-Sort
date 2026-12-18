#include "../bubble_sort.h"

#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures = 0;

static void check(bool passed, const char *name) {
    printf("%s  %s\n", passed ? "pass" : "FAIL", name);
    failures += passed ? 0 : 1;
}

static int compare_ints(const void *left, const void *right) {
    const int a = *(const int *)left;
    const int b = *(const int *)right;
    return (a > b) - (a < b);
}

/* A small random number generator, so that every computer runs the same tests */
static unsigned next_random(void) {
    static unsigned state = 1;
    state = (state * 1103515245u + 12345u) & 0x7fffffffu;
    return state >> 8;
}

static size_t count_inversions(const int *numbers, size_t count) {
    size_t inversions = 0;
    for (size_t i = 0; i < count; ++i) {
        for (size_t j = i + 1; j < count; ++j) {
            inversions += numbers[i] > numbers[j] ? 1 : 0;
        }
    }
    return inversions;
}

static void test_against_qsort(void) {
    enum { MAX = 80 };
    bool is_sorted = true;
    bool is_exact = true;
    for (int round = 0; round < 2000; ++round) {
        int numbers[MAX + 2];
        int expected[MAX];
        const size_t count = next_random() % (MAX + 1);
        const unsigned range = round % 2 == 0 ? 10 : 100000; /* Half of them have many repeats */
        for (size_t i = 0; i < count; ++i) {
            expected[i] = (int)(next_random() % range) - (int)(range / 2);
        }
        /* The values on both sides show whether the sort went too far */
        numbers[0] = INT_MAX;
        numbers[count + 1] = INT_MIN;
        memcpy(numbers + 1, expected, count * sizeof *numbers);
        const size_t inversions = count_inversions(expected, count);
        const SortStats stats = bubble_sort(numbers + 1, count, sizeof *numbers, compare_ints, NULL, NULL);
        qsort(expected, count, sizeof *expected, compare_ints);
        is_sorted = is_sorted && memcmp(numbers + 1, expected, count * sizeof *numbers) == 0 && numbers[0] == INT_MAX &&
                    numbers[count + 1] == INT_MIN;
        is_exact = is_exact && stats.swaps == inversions && stats.comparisons <= count * count / 2;
    }
    check(is_sorted, "agrees with qsort for 2,000 random arrays, and stays inside them");
    check(is_exact, "makes one swap for each pair in the wrong order, and no more");
}

static void test_edges(void) {
    int one = 5;
    const SortStats empty = bubble_sort(NULL, 0, sizeof one, compare_ints, NULL, NULL);
    const SortStats single = bubble_sort(&one, 1, sizeof one, compare_ints, NULL, NULL);
    check(empty.comparisons == 0 && single.comparisons == 0 && one == 5, "accepts no items, or only one");

    int extremes[] = {INT_MAX, 0, INT_MIN, -1, 1};
    bubble_sort(extremes, 5, sizeof *extremes, compare_ints, NULL, NULL);
    check(extremes[0] == INT_MIN && extremes[1] == -1 && extremes[2] == 0 && extremes[3] == 1 && extremes[4] == INT_MAX,
          "sorts the largest and smallest numbers");
}

static void test_stats(void) {
    int sorted[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    const SortStats best = bubble_sort(sorted, 9, sizeof *sorted, compare_ints, NULL, NULL);
    check(best.passes == 1 && best.comparisons == 8 && best.swaps == 0, "checks a sorted array only once");

    int reversed[] = {9, 8, 7, 6, 5, 4, 3, 2, 1};
    const SortStats worst = bubble_sort(reversed, 9, sizeof *reversed, compare_ints, NULL, NULL);
    check(worst.comparisons == 36 && worst.swaps == 36, "needs the most work for a reversed array");
}

typedef struct {
    char name[21]; /* An odd size, with no padding to hide mistakes */
    char key;
} Record;

static int compare_keys(const void *left, const void *right) {
    return ((const Record *)left)->key - ((const Record *)right)->key;
}

static void test_records(void) {
    Record records[200];
    for (int i = 0; i < 200; ++i) {
        snprintf(records[i].name, sizeof records[i].name, "record %03d", i);
        records[i].key = (char)('a' + next_random() % 5);
    }
    bubble_sort(records, 200, sizeof *records, compare_keys, NULL, NULL);
    bool is_stable = true;
    for (int i = 1; i < 200; ++i) {
        const int order = compare_keys(&records[i - 1], &records[i]);
        is_stable = is_stable && (order < 0 || (order == 0 && strcmp(records[i - 1].name, records[i].name) < 0));
    }
    check(is_stable, "sorts structs, and keeps equal ones in order");
}

static int compare_words(const void *left, const void *right) {
    return strcmp(*(const char *const *)left, *(const char *const *)right);
}

static void test_words(void) {
    const char *words[] = {"pear", "fig", "apple"};
    const char *const apple = words[2];
    bubble_sort(words, 3, sizeof *words, compare_words, NULL, NULL);
    check(strcmp(words[1], "fig") == 0 && strcmp(words[2], "pear") == 0 && words[0] == apple,
          "sorts words by moving only their pointers");
}

typedef struct {
    int numbers[9];
    size_t swaps;
    size_t pass;
    bool is_valid;
} Replay;

/* Repeats each swap on a copy of the array */
static void replay_swap(size_t pass, size_t index, void *context) {
    Replay *const replay = context;
    int *const item = replay->numbers + index;
    replay->is_valid = replay->is_valid && index < 8 && pass >= replay->pass && item[0] > item[1];
    const int number = item[0];
    item[0] = item[1];
    item[1] = number;
    replay->pass = pass;
    ++replay->swaps;
}

static void test_watching(void) {
    int numbers[] = {7, 3, 9, 4, 6, 1, 2, 8, 5};
    Replay replay = {{7, 3, 9, 4, 6, 1, 2, 8, 5}, 0, 1, true};
    const SortStats stats = bubble_sort(numbers, 9, sizeof *numbers, compare_ints, replay_swap, &replay);
    check(replay.is_valid && replay.swaps == stats.swaps && memcmp(numbers, replay.numbers, sizeof numbers) == 0,
          "reports every swap");
}

int main(void) {
    test_against_qsort();
    test_edges();
    test_stats();
    test_records();
    test_words();
    test_watching();
    printf(failures == 0 ? "\nAll tests passed\n" : "\nSome tests failed\n");
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
