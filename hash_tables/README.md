# Hash Tables

This directory contains C projects about hash tables.

## Files

| File | Description |
|------|-------------|
| `hash_tables.h` | Header file with the data structures and function prototypes |
| `0-hash_table_create.c` | Function that creates a hash table |
| `1-djb2.c` | Hash function implementing the djb2 algorithm |

## Compilation

    gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hash

## Tasks

### 0. Create a hash table

`hash_table_t *hash_table_create(unsigned long int size);`

Creates a hash table with an array of `size` cells, all set to `NULL`.
Returns a pointer to the new table, or `NULL` on failure.
