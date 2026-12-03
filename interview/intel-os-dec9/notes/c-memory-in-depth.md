# C memory in depth — static, automatic, dynamic

Companion reading: kaiwanTECH *Memory Management* parts 1–2 (`references/library/training/kaiwantech/memory-management-legacy/`); *Hands-On System Programming with Linux* (Billimoria, 2018), chapters on virtual memory, dynamic allocation, and memory issues; masterclass `03-c-toolchain-and-startup/sections/day-003-dynamic-memory-and-lifetime.md`. Verify allocator behaviour against glibc's `malloc/malloc.c` and `man 3 malloc`.

## Part 1 — "Where does my variable actually live?"

Here's a small program. Before reading on, guess: where in memory is each of these?

```c
int g_init = 5;            /* ?  */
int g_zero;                /* ?  */
static int s_file = 7;     /* ?  */
const char *msg = "hi";    /* msg itself? and the bytes "hi"? */

int main(void)
{
    int local = 1;                    /* ?  */
    static int counter;               /* ?  */
    int *heap = malloc(sizeof *heap); /* heap itself? and *heap? */
    ...
}
```

Think about it for a moment…

Okay — here's the map of every Linux process, low addresses at the bottom:

```
 high  ┌──────────────────────┐
       │ kernel (not yours)   │
       ├──────────────────────┤
       │ stack   ↓ grows down │  local, the pointer variable heap, return addresses
       │                      │
       │ mmap region          │  shared libs (libc.so), big mallocs, mmap()
       │                      │
       │ heap    ↑ grows up   │  *heap  (small malloc)
       ├──────────────────────┤
       │ .bss                 │  g_zero, counter       (zero-initialized)
       │ .data                │  g_init, s_file, msg   (initialized)
       │ .rodata              │  "hi"                  (read-only)
       │ .text                │  main()                (code)
 low   └──────────────────────┘
```

Notice the surprise: `static int counter` is declared *inside* `main`, yet it doesn't live on the stack at all! It lives in `.bss`, right next to the globals.

And `msg`? Two things: the **pointer** `msg` is in `.data`; the **bytes** `"hi"` are in `.rodata`.

### Don't take my word for it — try it

```c
/* where.c */
#include <stdio.h>
#include <stdlib.h>
int g_init = 5, g_zero;
int main(void)
{
    int local; static int counter; int *h = malloc(16);
    printf("text  %p\nrodata%p\ndata  %p\nbss   %p\nheap  %p\nstack %p\n",
           (void *)main, (void *)"hi", (void *)&g_init, (void *)&counter,
           (void *)h, (void *)&local);
    getchar();                 /* pause: look at /proc/<pid>/maps now */
    free(h);
}
```

```
gcc -O0 where.c -o where && ./where &
cat /proc/$!/maps
nm where | grep -E 'g_init|g_zero|counter'     # D = .data, B = .bss
```

Match each address to a line in `maps`. Every variable has a home, and now you can *see* it.

> **Storage duration** — how long an object lives:
> - **automatic** — function locals; born at `{`, dead at `}`. On the stack.
> - **static** — globals and `static` locals; alive for the whole program, initialized once before `main`. In `.data`/`.bss`.
> - **allocated** — `malloc`/`calloc`/`realloc`; alive until *you* call `free`. On the heap or mmap region.
> - **thread** — `_Thread_local`; one copy per thread.

**Moral:** "stack versus heap" is too simple. Ask *how long does it live* and *who frees it*.

## Part 2 — The stack: fast, automatic… and dangerous

Quick puzzle. What's wrong here?

```c
int *make_counter(void)
{
    int c = 0;
    return &c;
}
```

…The compiler even warns you: `function returns address of local variable`. `c` dies at the closing `}`. The caller gets a **dangling pointer** to stack memory that the *next* function call will happily overwrite.

The stack is wonderful: allocation is one instruction (`sub rsp, N`), freeing is free, and it's always hot in cache. But:

- **It's small.** Check yours: `ulimit -s` → usually 8192 KB in user space. In the kernel, a task's stack is just **16 KB**. A `char buf[64 * 1024]` local in a driver? Instant stack overflow — that's why the kernel has `-Wframe-larger-than`.
- **It's not initialized.** `int x; printf("%d", x);` prints whatever garbage was left there. Undefined behaviour.
- **It dies with the function.** Never return or store `&local` anywhere that outlives the call.

<< VLAs (`int a[n];`) and `alloca()` allocate on the stack at runtime. With a large or attacker-controlled `n`, they smash the stack silently. The Linux kernel *banned* VLAs (built with `-Wvla`) for exactly this reason. >>

**Moral:** the stack is for small, short-lived things. Anything big, or anything that must outlive the function, goes elsewhere.

## Part 3 — The many faces of `static`

Ah, `static` — one keyword, *three* different jobs. This trips up a lot of people in interviews.

```c
static int hits;               /* 1. file scope: INTERNAL LINKAGE   */

static void helper(void) {}    /* 2. static function: same — private to this .c file */

int next_id(void)
{
    static int id = 100;       /* 3. block scope: STATIC STORAGE DURATION */
    return id++;
}
```

1–2. At **file scope**, `static` means *"not visible to other `.c` files"*. The linker won't export the symbol. In a kernel module, almost every function is `static` for this reason — no namespace pollution.
3. **Inside a function**, `static` means *"lives for the whole program, initialized once"*. `next_id()` returns 100, 101, 102… The `= 100` happens **once**, at load time, not on every call.

### Try it

```
nm where | grep -i ' [bBdDtT] '     # capital = global, lowercase = static (local symbol)
```

<< And here's why Part 3 meets Day 2: a `static` local is **shared state**. Two threads calling `next_id()` at once? That's the `i++` race from synchronization Part 1, hiding inside an innocent-looking function. `strtok()` has exactly this problem — that's why `strtok_r()` exists. >>

**Moral:** at file scope, `static` hides; inside a function, `static` persists. And persistent means shared.

## Part 4 — `malloc` and friends: the API

```c
#include <stdlib.h>

void *malloc(size_t size);                  /* uninitialized bytes */
void *calloc(size_t n, size_t size);        /* n*size bytes, ALL ZERO, overflow-checked */
void *realloc(void *p, size_t size);        /* resize: may MOVE the block */
void  free(void *p);                        /* free(NULL) is a safe no-op */
```

All return `NULL` on failure. Always check.

### The idioms that save you

```c
struct node *n = malloc(sizeof *n);          /* sizeof *n, not sizeof(struct node) */
if (!n)
        return -ENOMEM;
```

Why `sizeof *n`? If someone later changes the type of `n`, the size follows automatically. `sizeof(struct node)` silently goes stale.

<< No cast! In C, `void *` converts to any object pointer implicitly. `(struct node *)malloc(...)` is a C++ habit; in C it can even hide a missing `#include <stdlib.h>`. >>

### `calloc` versus `malloc` — it's not just "zeroed"

Puzzle: what's the difference between these two?

```c
int *a = malloc(n * sizeof *a);
int *b = calloc(n, sizeof *b);
```

Two differences, and the second one is the one interviewers care about:

1. `calloc` memory is **zero-filled**. `malloc` memory is garbage.
2. `calloc` **checks `n * size` for overflow**. With `n = 1ULL << 62` and `size = 8`, `n * sizeof *a` wraps around to a tiny number — `malloc` happily returns a small block, and your loop writes far past it. `calloc` returns `NULL` instead.

That's exactly the hidden-test trap in your HackerRank problems. For `realloc`, glibc offers the same protection: `reallocarray(p, n, size)`.

<< Bonus: for big blocks, glibc's `calloc` skips the `memset` entirely — fresh pages from the kernel via `mmap` are *already* zero. So `calloc` can be as fast as `malloc`. >>

### `realloc` — the leak everyone writes once

```c
a = realloc(a, 2 * n * sizeof *a);          /* WRONG */
```

You aced this one in the quiz: if `realloc` fails it returns `NULL`, you overwrite `a`, and the original block is leaked. The right way:

```c
int *tmp = realloc(a, 2 * n * sizeof *a);
if (!tmp) {
        free(a);                             /* or keep using a — your choice */
        return -ENOMEM;
}
a = tmp;                                     /* a may have MOVED: old pointers into it are now dangling */
```

And notice that last comment. Any other pointer into the old block — `int *mid = &a[5];` — is **dangling** after a move.

<< `realloc(p, 0)` is a mess: implementation-defined in C17, undefined in C23. Just call `free(p)`. And `malloc(0)` may return `NULL` *or* a unique pointer you must not dereference. Don't rely on either. >>

**Moral:** check every return, size with `sizeof *p`, let `calloc` do the multiplication, and never assign `realloc` straight back.

## Part 5 — What `malloc` really does under the hood

Here's the eye-opener: `malloc` is **not a system call**. It's a library function in glibc. The kernel knows nothing about your 16-byte allocation.

What the kernel gives glibc is **pages** — 4 KB at a time — through two system calls:

- **`brk()`/`sbrk()`** — moves the end of the heap up. Used for small allocations.
- **`mmap()`** — maps a fresh, separate region. Used for big allocations: by default **≥ 128 KB** (`M_MMAP_THRESHOLD`, adjusted dynamically).

glibc then carves those pages into **chunks**. Each chunk has a small header just *before* the pointer you get — that's how `free(p)` knows the size without you telling it:

```
            ┌─────────────┬──────────────────────────────┐
            │ size | flags│  your 24 bytes ...           │
            └─────────────┴──────────────────────────────┘
                          ↑
                          p = malloc(24)   (16-byte aligned on x86-64)
```

Freed chunks go into **bins** (tcache per thread, fastbins, small/large bins) and are reused. `free` usually does *not* give memory back to the kernel.

### Try it — watch glibc talk to the kernel

```c
/* m.c */
#include <stdlib.h>
int main(void)
{
    void *small = malloc(100);
    void *big   = malloc(1 << 20);     /* 1 MB */
    free(big);
    free(small);
}
```

```
gcc m.c -o m && strace -e trace=brk,mmap,munmap ./m 2>&1 | tail -6
```

You'll see a `brk` for the small one, an `mmap` of ~1 MB for the big one, and a `munmap` when you free it. The small `free`? No syscall at all — glibc just keeps it.

### And then: overcommit

One more surprise. On Linux, `malloc(1 << 30)` — a whole gigabyte — usually *succeeds instantly*, even on a small VM. Why?

`mmap` only creates a **VMA** in your `mm` (remember Day 1!). No physical RAM is given yet. Each page gets real memory only on **first touch**, through a page fault. That's **demand paging**, and Linux's default overcommit policy lets you promise more than exists.

```
cat /proc/sys/vm/overcommit_memory     # 0 = heuristic (default)
```

If everyone actually touches their promises, the **OOM killer** picks a process and kills it. So `malloc` returning non-NULL doesn't guarantee the memory exists!

**Moral:** `malloc` is a user-space shop; the kernel is the wholesaler selling pages; and the pages aren't delivered until you open the box.

## Part 6 — The five classic bugs (and how to catch every one)

| Bug | Example | Symptom |
|---|---|---|
| **Leak** | `malloc` without `free` | memory grows until OOM |
| **Use-after-free** | `free(p); p->x = 1;` | random corruption, exploits |
| **Double free** | `free(p); free(p);` | `free(): double free detected` abort |
| **Overflow** | `a[n]` on an `n`-element array | corrupts the *next* chunk's header |
| **Uninitialized read** | `malloc` then read before write | garbage, differs run to run |

The defensive habit: after `free(p);`, write `p = NULL;`. A later `free(p)` becomes harmless, and a use crashes *loudly* at address 0 instead of silently corrupting.

### Try it — make the tools catch you

Write `bugs.c` yourself with all five bugs in separate functions selected by `argv[1]`, then:

```
gcc -g -fsanitize=address,undefined bugs.c -o bugs && ./bugs uaf
valgrind --leak-check=full ./bugs-noasan leak
```

ASan prints the *exact line* of the bad access **and** the line where the memory was freed. Valgrind's `--track-origins=yes` finds uninitialized reads. In the kernel, the same jobs are done by **KASAN**, **kmemleak** and **SLUB debug** — Kaiwan's *Linux Kernel Debugging* book covers all three.

**Moral:** you will write these bugs. The professional difference is catching them in seconds with ASan, not in weeks in production.

## Part 7 — The "2D array" that isn't

Three ways to get a "matrix", and they are **not** interchangeable. You got this right in the quiz; now let's see why.

```c
/* 1. real 2D array: ONE contiguous block, rows back to back */
int m[3][4];                     /* m decays to int (*)[4] */

/* 2. pointer-to-pointer: a table of row pointers + separate rows */
int **g = malloc(r * sizeof *g);
for (int i = 0; i < r; i++)
        g[i] = malloc(c * sizeof *g[i]);    /* r+1 allocations, r+1 frees */

/* 3. one block, indexed by hand (often the best) */
int *f = malloc((size_t)r * c * sizeof *f);
f[i * c + j] = 7;                /* one malloc, one free, cache-friendly */
```

```
 1. m:   [r0c0 r0c1 r0c2 r0c3][r1c0 ...][r2c0 ...]         one block
 2. g:   [ptr0|ptr1|ptr2] ─→ [row0]   ─→ [row1]   ─→ [row2]  scattered
 3. f:   [r0c0 ... r0c3 r1c0 ... r2c3]                      one block
```

Freeing form 2: **rows first, then the table** (free the table first and `g[i]` is a use-after-free). And if row 3 of 5 fails to allocate, free rows 0–2 *and* the table before returning — the error path is where real code leaks.

Notice the `(size_t)` cast in form 3: `r * c` in `int` can overflow before it's widened. Same trap as Part 4.

**Moral:** a real 2D array is one block; `int **` is a table of pointers. Choose deliberately.

## Part 8 — Same ideas, kernel edition

Everything above has a kernel twin. This is the bridge to your Day 2 evening block:

| User space | Kernel | Note |
|---|---|---|
| `malloc` | `kmalloc(size, GFP_KERNEL)` | physically contiguous, slab allocator on top of the buddy allocator |
| `calloc` | `kzalloc`, `kcalloc(n, size, flags)` | zeroed; `kcalloc` overflow-checks like `calloc` |
| `realloc` | `krealloc` | same "may move" rule |
| big `malloc` via `mmap` | `vmalloc` | virtually contiguous, physically scattered |
| `free` | `kfree`, `vfree` | `kfree(NULL)` is a no-op too |
| — | `GFP_ATOMIC` | must not sleep: use under a spinlock or in an IRQ (Day 2 Part 2!) |
| — | `devm_kzalloc` | freed automatically when the driver detaches |

```
sudo cat /proc/slabinfo | head          # the kernel's own "bins"
```

**Moral:** learn the user-space allocator deeply once, and the kernel's version is mostly new names for the same ideas.

## Your turn

1. Where do `static int x;` inside a function, and `"hello"` in `char *s = "hello";`, each live? What happens on `s[0] = 'H';`?
2. Why is `calloc(n, size)` safer than `malloc(n * size)`? Give the exact failure.
3. `malloc(1 << 30)` succeeds on a 2 GB VM. Is the memory really there? When does it become real?
4. `strace` shows no syscall when you `free` a small block. Where did the memory go?
5. Exercise (you write it): `c/05-matrix.c` — read `r c`, allocate form 2 (`int **`) with a checked `malloc` per row, fill `g[i][j] = i * c + j`, print row sums, free everything. On any allocation failure, free what you already have. Reject `r <= 0` or `c <= 0`. Run it under `-fsanitize=address` and with `valgrind --leak-check=full`: zero errors, zero leaks.
