# Doubly Linked Lists

This directory contains C projects about doubly linked lists.

## Files

| File | Description |
|------|-------------|
| `lists.h` | Header file with the `dlistint_t` structure and function prototypes |
| `0-print_dlistint.c` | Function that prints all the elements of a `dlistint_t` list |
| `1-dlistint_len.c` | Function that returns the number of elements in a `dlistint_t` list |
| `2-add_dnodeint.c` | Function that adds a new node at the beginning of a `dlistint_t` list |
| `3-add_dnodeint_end.c` | Function that adds a new node at the end of a `dlistint_t` list |
| `4-free_dlistint.c` | Function that frees a `dlistint_t` list |
| `5-get_dnodeint.c` | Function that returns the nth node of a `dlistint_t` list |
| `6-sum_dlistint.c` | Function that returns the sum of all the data of a `dlistint_t` list |
| `7-insert_dnodeint.c` | Function that inserts a new node at a given position |
| `8-delete_dnodeint.c` | Function that deletes the node at a given index |

## Compilation

    gcc -Wall -pedantic -Werror -Wextra -std=gnu89 *.c -o a

## Tasks

### 0. Print list

`size_t print_dlistint(const dlistint_t *h);`

Prints all the elements of a `dlistint_t` list and returns the number of nodes.
