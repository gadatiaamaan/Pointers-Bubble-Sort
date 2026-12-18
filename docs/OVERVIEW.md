# Bubble Sort with Pointers at a Glance

**A sorting function in C that works on any type of data, and a program that shows every step it takes.**

---

## In plain terms

Bubble sort is often the first sorting method people learn. It walks along a list, compares each pair of neighbors, and swaps them if they're in the wrong order. Large values drift to the end like bubbles, which gives it its name.

This program sorts numbers or words and shows the list after each swap, so you can watch it happen.

## For engineers

A generic sort in **C11** with the same style of interface as `qsort`.

- **Works on any type:** items are handled as raw bytes through pointers, with a size and a comparison function from the caller.
- **Can be observed:** an optional callback receives every swap, so the sort itself never prints anything.
- **Stops early:** each pass ends where the last one made its final swap.
- **Stable:** equal items keep their order.
- **Tested against the standard library:** results match `qsort` for 2,000 random arrays, and guard values show that nothing outside the array is touched.

---

## A two-minute tour

| Do this | What it shows |
|---|---|
| `make run` | Nine numbers, sorted one swap at a time |
| `./pointers_and_bubbles 1 2 3 4 5` | A sorted list needs only one pass |
| `./pointers_and_bubbles 5 4 3 2 1` | A reversed list needs the most work |
| `./pointers_and_bubbles -w pear fig apple` | The same function sorting words |

---

## Questions and answers

**Why write a bubble sort?**
To practice pointers, not to sort quickly. It's small enough that the interesting part is how C handles types, memory, and functions.

**How can one function sort any type?**
It never looks inside an item. It gets the address of the first one and the size of each, works out where the others are, and asks the caller's function which of two goes first.

**Why not compare numbers by subtracting them?**
It's a common shortcut, but it can overflow. The largest number minus a negative one doesn't fit in an `int`, which is undefined behavior in C. Comparing with `(a > b) - (a < b)` is always safe.

**How fast is it?**
It needs one pass, or n - 1 comparisons, for a sorted list, and n(n - 1) / 2 in the worst case. `qsort` is a much better choice for large lists.

**What changed from the first version?**
The first version sorted correctly, but only nine numbers that were fixed in the code. It also kept comparing after everything was in order. This one takes any input and any type, and sorts the same sample with 31 comparisons instead of 36.

**What are its limits?**
Words are compared by character code, so capital letters come before lowercase ones.

---

## Key facts

| | |
|---|---|
| **Stack** | C11 and Make, with no other dependencies |
| **Algorithm** | Bubble sort: stable, in place, with early exit |
| **Tests** | 21 checks: `make test` |
| **Setup** | One command: `make run` |

## Links

- **Source code:** [github.com/gadatiaamaan/Pointers-Bubble-Sort](https://github.com/gadatiaamaan/Pointers-Bubble-Sort)
- **Run it, and use the sort in your own code:** [README.md](../README.md)
