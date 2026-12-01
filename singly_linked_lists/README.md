# Singly Linked Lists

This directory contains C projects about singly linked lists.

## Files

| File | Description |
|------|-------------|
| `lists.h` | Header file with the `list_t` structure and function prototypes |
| `0-print_list.c` | Function that prints all the elements of a `list_t` list |

## Compilation

    gcc -Wall -pedantic -Werror -Wextra -std=gnu89 *.c -o a

## Tasks

### 0. Print list

`size_t print_list(const list_t *h);`

Prints all the elements of a `list_t` list and returns the number of nodes.
If `str` is `NULL`, it prints `[0] (nil)`.
