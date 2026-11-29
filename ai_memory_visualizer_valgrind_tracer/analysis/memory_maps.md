# Memory Maps Analysis


This document analyzes the memory behavior of stack_example.c (mandatory)
and aliasing_example.c (mandatory), with heap_example.c included as
additional context.

## 1. stack_example.c — Recursion and Stack Frames

### Call chain

main calls walk_stack(depth=0), which calls walk_stack(depth=1), which
calls walk_stack(depth=2), which calls walk_stack(depth=3) as the base
case with no further recursion.

### Stack state at the deepest point (depth=3)

STACK (oldest frame at top, newest at bottom):
- main's frame
- walk_stack(depth=0): marker=0   <- paused, still alive, not active
- walk_stack(depth=1): marker=10  <- paused
- walk_stack(depth=2): marker=20  <- paused
- walk_stack(depth=3): marker=30  <- currently active
- dump_frame("enter", 3)          <- newest frame, currently executing
  local_int=103, local_buf[16], p_local -> &local_int (same frame)

### Variable lifetimes

Each call to walk_stack creates an entirely independent copy of depth,
max_depth, and marker in its own frame. These are NOT shared storage,
even though the variable names are identical across calls.

local_int, local_buf, and p_local inside dump_frame have a lifetime that
ends at the closing brace of dump_frame itself, not at the closing brace
of the calling walk_stack.

### Aliasing inside dump_frame

p_local = &local_int aliases local_int within the same stack frame. This
is safe here because p_local is never used after dump_frame returns.

### Documented AI-correction example #1

Initial wrong assumption: deeper recursive calls should have higher
stack addresses than earlier ones, since they happen later in time.

Why wrong: on x86-64 Linux the stack grows downward, toward lower
addresses. Each deeper call frame sits at a smaller address than its
caller.

Verified with actual output of ./stack_example:
depth=0 marker addr 0x7ffe6017e364
depth=1 marker addr 0x7ffe6017e334
depth=2 marker addr 0x7ffe6017e304
depth=3 marker addr 0x7ffe6017e2d4

Addresses decrease as depth increases, confirming downward growth. This
matters because a stack buffer overflow usually corrupts data at lower
addresses, which is how it can eventually reach the saved return
address.

The run also confirmed each depth's marker value stayed the same on
entry and exit, proving deeper calls never touched earlier frames.

## 2. aliasing_example.c - Heap Aliasing and Use-After-Free

Step by step trace:

1. main starts with a=NULL, b=NULL, n=5, all on the stack.
2. make_numbers(5) is called, with its own local n, i, and arr.
3. Inside make_numbers, malloc allocates 20 bytes on the heap. arr
   points to that address.
4. The loop fills the heap block with 0, 11, 22, 33, 44.
5. return arr copies the pointer value back to main. make_numbers'
   own stack frame is destroyed here, but the heap block is totally
   unaffected, because heap lifetime does not depend on any stack
   frame's lifetime.
6. Back in main, a holds the heap address.
7. b = a makes b hold the exact same address. This is aliasing: two
   separate stack variables now point at the same heap block.
8. a[2] and b[2] both read the same bytes and print 22. No bug yet.
9. free(a) releases the heap block. This does not change the values
   of a or b on the stack, both still hold the same address. They are
   now dangling pointers.
10. b[2] is read after the free. This is a use after free read.
11. b[3] = 1234 is a use after free write, more dangerous than a read
    because it can corrupt allocator metadata.

Aliasing summary:
a is declared in main, holds the heap address, used to call free(a).
b is declared in main, holds the same address as a, used after the
block was already freed.

The bug is not a vague "invalid pointer". Precisely: free() was called
once correctly through a, but the program kept dereferencing the same
freed address through the alias b, both for reading and for writing,
after its lifetime had already ended.

### Documented AI-correction example #2

Initial speculative claim: reading b[2] after free(a) might print the
old value 22 by chance, if the allocator has not yet reused the block,
or a random garbage value if it has.

Actual output of ./aliasing_example:
a=0x559adbe576b0 b=0x559adbe576b0 a[2]=22 b[2]=22
after free(a): b=0x559adbe576b0 dangling
reading b[2]=708146576
wrote b[3]=1234

The value printed was 708146576, not 22. This shows the memory was
already overwritten between free(a) and the read of b[2], consistent
with glibc's allocator writing internal free-list metadata into the
just freed block immediately upon free(). The corrected, stronger
lesson: freed memory should never be assumed to retain its old value
even momentarily. Immediate corruption by the allocator itself is a
realistic outcome, not just a remote theoretical risk tied to a future
reallocation.

## 3. heap_example.c - Ownership and a Deliberate Leak

person_new performs two separate heap allocations per Person: one for
the Person struct itself, and one for the name string inside it. A
complete, correct free of a Person requires freeing both blocks.

In main, bob is freed correctly, both bob->name and bob itself. alice
is only passed to person_free_partial, which frees only the Person
struct and never frees alice->name. The heap block originally allocated
for alice->name becomes unreachable the moment free(p) runs on alice,
since its only pointer was stored inside the very struct just freed.
This is a deterministic memory leak, matching the program's own printed
message about a deliberate leak.
