# Valgrind Analysis

This document interprets actual Valgrind Memcheck output from running
aliasing_example and heap_example, compiled with debug symbols (-g) and
run under: valgrind --leak-check=full --show-leak-kinds=all
--track-origins=yes

## 1. aliasing_example - Valgrind Output Analysis

Three errors were reported, all use-after-free, zero memory leaks.

Error 1: Invalid read of size 4, in main, at the line reading a[2] and
b[2]. Address is 8 bytes inside a block of size 20, freed earlier by
free(a) in main, originally allocated by malloc inside make_numbers.
Classification: use-after-free read.

Error 2: Invalid write of size 4, in main, at the line b[3] = 1234.
Same freed block. Classification: use-after-free write.

Error 3: Invalid read of size 4, in main, at the line printing b[3].
Same freed block. Classification: use-after-free read.

HEAP SUMMARY: in use at exit 0 bytes in 0 blocks, total heap usage 2
allocs 2 frees. All heap blocks were freed, no leaks are possible. This
confirms the bug here is not a leak, it is purely use-after-free: the
single malloc was matched by a single free, but the freed address was
read and written again afterward through the alias b.

## 2. heap_example - Valgrind Output Analysis

One error reported: a definite memory leak, zero invalid reads or
writes.

Leak: 6 bytes in 1 block, definitely lost, allocated by malloc inside
person_new, called from main. The 6 bytes match exactly the string
"Alice" (5 characters) plus 1 byte for the null terminator, so this is
alice->name.

Lifetime violation: alice is freed through person_free_partial, which
only calls free(p) on the Person struct itself and never frees
p->name. The only pointer that ever held the address of alice->name
was the name field inside the alice struct. Once free(p) runs on that
struct, that pointer is gone along with it, so the heap block
originally holding "Alice" becomes permanently unreachable. This is a
leak due to lost ownership: the struct owned a pointer to the string,
but was freed before the string itself was freed, and nothing else in
the program retained that address.

HEAP SUMMARY: in use at exit 6 bytes in 1 blocks, total heap usage 5
allocs, 4 frees. Reading the code alone predicts 4 allocations, two
per Person (the struct and the name), for two people. The reported 5
allocations do not match this count exactly, which is noted here
rather than assumed away: the extra allocation may come from internal
library behavior (for example stdio buffering) rather than from the
program's own explicit malloc calls, and this was not independently
confirmed, so it is stated as an open observation instead of a
certain claim.

## 2. heap_example - Valgrind Output Analysis

One error reported: a definite memory leak, zero invalid reads or
writes.

Leak: 6 bytes in 1 block, definitely lost, allocated by malloc inside
person_new, called from main. The 6 bytes match exactly the string
"Alice" (5 characters) plus 1 byte for the null terminator, so this is
alice->name.

Lifetime violation: alice is freed through person_free_partial, which
only calls free(p) on the Person struct itself and never frees
p->name. The only pointer that ever held the address of alice->name
was the name field inside the alice struct. Once free(p) runs on that
struct, that pointer is gone along with it, so the heap block
originally holding "Alice" becomes permanently unreachable. This is a
leak due to lost ownership: the struct owned a pointer to the string,
but was freed before the string itself was freed, and nothing else in
the program retained that address.

HEAP SUMMARY: in use at exit 6 bytes in 1 blocks, total heap usage 5
allocs, 4 frees. Reading the code alone predicts 4 allocations, two
per Person (the struct and the name), for two people. The reported 5
allocations do not match this count exactly, which is noted here
rather than assumed away: the extra allocation may come from internal
library behavior (for example stdio buffering) rather than from the
program's own explicit malloc calls, and this was not independently
confirmed, so it is stated as an open observation instead of a
certain claim.

## 3. Documented AI Correction

Initial AI interpretation: the normal execution printed
708146576 when reading b[2] after free(a). This was interpreted as
evidence that the allocator had overwritten the freed memory.

Actual Valgrind execution printed 22 for the same read.

Why the initial interpretation was incomplete: freed memory must
never be accessed because its lifetime has ended. However, the exact
value observed after free is not predictable. It may differ between
normal execution and Valgrind because they use different memory
management behavior.

The normal execution and Valgrind execution produced different
values for the same invalid read. Therefore, the value 708146576
is not guaranteed, and the old value 22 is not guaranteed either.

The correct conclusion is that reading or writing through b after
free(a) is a use-after-free error, regardless of the value printed.
The Valgrind report confirms the invalid memory access independently
of the displayed value.

## 4. Comparison and Final Conclusions

aliasing_example:
- Three invalid memory accesses were reported.
- Two invalid reads and one invalid write.
- All are use-after-free errors involving the same 20-byte heap block.
- Total heap usage: 2 allocs and 2 frees.
- No memory leaks were reported.

heap_example:
- One definite memory leak was reported.
- The leaked block is 6 bytes, corresponding to alice->name.
- The cause is losing ownership of the allocated string when the
  Person structure is freed without freeing its name.
- Total heap usage: 5 allocs and 4 frees.
- 6 bytes remained in use at program exit.

Final conclusion:

Valgrind reports specific memory misuse rather than simply identifying
a general programming problem. In aliasing_example, the problem is
accessing freed memory through an aliasing pointer. In heap_example,
the problem is losing ownership of dynamically allocated memory
without releasing it.

The memory maps from Task 1 helped identify the lifetime of each
object, the relationship between pointers, and the exact reason
behind each Valgrind warning.

AI explanations were treated as initial hypotheses and checked
against actual program output and Valgrind reports.

