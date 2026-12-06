# Hash Tables

This directory contains C projects about hash tables.

## Files

| File | Description |
|------|-------------|
| `hash_tables.h` | Header file with the data structures and function prototypes |
| `0-hash_table_create.c` | Function that creates a hash table |
| `1-djb2.c` | Hash function implementing the djb2 algorithm |
| `2-key_index.c` | Function that gives the index of a key |
| `3-hash_table_set.c` | Function that adds or updates an element in a hash table |
| `4-hash_table_get.c` | Function that retrieves a value associated with a key |
| `5-hash_table_print.c` | Function that prints a hash table |
| `6-hash_table_delete.c` | Function that deletes a hash table |

## Compilation

    gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hash

## Tasks

### 0. Create a hash table

`hash_table_t *hash_table_create(unsigned long int size);`

Creates a hash table with an array of `size` cells, all set to `NULL`.
Returns a pointer to the new table, or `NULL` on failure.
