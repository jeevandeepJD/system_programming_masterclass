# Day 2 — Kernel synchronization

Companion reading: kaiwanTECH *Kernel Internals 2024* module 09, `09-kernel-synchronization-locking.pdf` (pages cited below); *Linux Kernel Programming* 2e, chapters 12–13 ("Kernel Synchronization", parts 1 and 2). Verify against `~/Documents/linux` (`origin/master`).

## Part 1 — "So what's the big deal?"

Let's start with a simple question. Two threads call `foo()`:

```c
void foo(void)
{
    int x = 0;
    x += 10;
    printf("%d\n", x);
}
```

Dangerous? Think about it for a moment…

**No!** `x` is local. It lives on the stack, every thread has its own stack, so every thread has its own `x`. Nothing shared, nothing at risk.

Now change one word:

```c
static int x;          /* <-- now it's global */
void foo(void)
{
    x += 10;
    printf("%d\n", x);
}
```

*Now* it's dangerous: **shared writable data** plus code that **can run in parallel**. That's a **critical section**.

> A critical section is code that:
> - can run in parallel (concurrently), **AND**
> - works upon shared writable data — *shared state*.
>
> Both conditions. Missing either one? Not a critical section. (module 09, p. 4–6)

<< Puzzle: a global modified only in a module's `init` function — critical section? No! `init` runs exactly once; it can't run in parallel with itself. >>

Okay, you've identified a critical section — congrats! Now what? Two things:

1. **Guarantee it runs alone** — serialized, one thread at a time (a lock, or a lock-free technique).
2. If you're in **atomic context**, also make it run **atomically** — to completion, without interruption.

Fail at this and you have a **data race**. That's a bug. Not "maybe a bug" — a bug.

### "But it's just `i++`, it's one line!"

Ah, the classic mistake (p. 7). One line of C is **not** one instruction. Don't take my word for it:

```c
/* inc.c */
static int i = 41;
int main(void) { i++; return 0; }
```

```
gcc -O0 -c inc.c && objdump -d inc.o | grep -A4 '<main>'
```

```
mov    0x0(%rip),%eax     # 1. load i into a register
add    $0x1,%eax          # 2. add 1 in the register
mov    %eax,0x0(%rip)     # 3. store it back
```

Three instructions. Now two CPUs:

```
  CPU 0                    CPU 1
  load i  (41)
                           load i  (41)
  add     (42)
                           add     (42)
  store   (42)
                           store   (42)     <-- one increment LOST
```

No crash, no warning, just wrong data. On a production server: off by one, once in a million runs. Good luck debugging *that*.

<< FYI: the kernel catches exactly this with **KCSAN** (mainline since 5.8). In user space: `-fsanitize=thread`, or `valgrind --tool=helgrind`. Even `-O2`'s single `addl` isn't atomic across CPUs without the `lock` prefix. >>

### Try it — watch a race happen (you write it)

1. Global `long counter = 0;`
2. Thread function: `counter++` one million times.
3. `main`: two `pthread_create`s, two `pthread_join`s, print `counter`.

```
gcc -O0 -pthread race.c -o race && for i in 1 2 3 4 5; do ./race; done
```

Same answer every time? Now wrap `counter++` in a `pthread_mutex_t`. What changed — and how much slower is it (`time ./race`)?

### Where does concurrency come from in the kernel? (p. 12)

1. **Hardware interrupts** — an IRQ arrives at practically any instruction, *on the same CPU*.
2. **Sleeping** — `kmalloc(GFP_KERNEL)`, `copy_from_user`, `mutex_lock`… the scheduler runs someone else.
3. **SMP** — N CPUs in the same kernel code at the same moment. Always assume SMP.
4. **Kernel preemption** — `CONFIG_PREEMPT`: a higher-priority task takes the CPU mid-function.

```
grep PREEMPT /boot/config-$(uname -r)
```

> "The difficulty lies not in the actual locking of code/data, it lies in the **correct and complete identification** of critical sections."

**Moral:** taking a lock is one line. Knowing *where* you need one is the skill.

### Your turn

1. A driver's `write()` increments a `static int count`. Critical section? Why?
2. Which source of concurrency exists even on one CPU with preemption off?
3. `race.c` prints 2000000 five times. Does that prove there's no race?

## Part 2 — The two weapons: spinlock and mutex

Here's a scene. Two people want the one bathroom in the house. The door is locked.

- Person A **stands at the door, rattling the handle**, over and over, until it opens.
- Person B **goes back to bed** and asks to be woken up when it's free.

Which one is smarter? …It depends! If the bathroom will be free in *two seconds*, going back to bed is silly — by the time you've lain down, it's free. If it'll be *twenty minutes*, rattling the handle is a waste of your whole morning.

That's the entire spinlock-versus-mutex decision. A is a **spinlock**. B is a **mutex**.

### The spinlock — rattle the handle (p. 22)

```c
#include <linux/spinlock.h>

static DEFINE_SPINLOCK(mylock);       /* or spin_lock_init(&mylock) */

spin_lock(&mylock);
/* ... critical section: SHORT, and NO SLEEPING ... */
spin_unlock(&mylock);
```

Conceptually it's `while (locked) ;` — burn CPU until the lock is free. (Not literally; the real one is a queued spinlock with an atomic compare-and-exchange.)

Uncontended? Practically free. Contended? That CPU is doing *nothing useful*, spinning. So: hold it for a tiny window.

And here's the big one. `spin_lock()` also **disables preemption** on that CPU. Think about why…

If you got preempted while holding it, every other CPU wanting that lock would spin until you got scheduled back — maybe milliseconds. Disaster. So the rule follows naturally:

> **You must NOT sleep while holding a spinlock.** No `mutex_lock`, no `kmalloc(GFP_KERNEL)`, no `copy_from_user`, no `msleep`. Holding a spinlock *is* atomic context.

### The mutex — go back to bed (p. 24)

```c
#include <linux/mutex.h>

static DEFINE_MUTEX(mymutex);         /* or mutex_init(&m) */

if (mutex_lock_interruptible(&mymutex))
        return -ERESTARTSYS;          /* a signal woke us; back out */
/* ... critical section: may be long, MAY sleep ... */
mutex_unlock(&mymutex);
```

Contended? The caller is put to **sleep** and the CPU runs someone else. When the owner unlocks, a waiter is woken.

<< Why `_interruptible`? Plain `mutex_lock()` sleeps *uninterruptibly* — state `D` in `ps`. Even `kill -9` can't get you out. Kaiwan's advice (from LKP Part 2): prefer `mutex_lock_interruptible()` wherever you can. >>

A mutex has an **owner** — the task that locked it must be the one to unlock it. And since it sleeps, a mutex is **process context only**.

<< `mutex_trylock()` and `spin_trylock()` return **1** if acquired, 0 if busy. The odd one out is the semaphore's `down_trylock()`: **0** means acquired. Classic trap! And don't use trylock to *test* whether a lock is held — that's inherently racy (p. 25). >>

### "How long is long?"

From the deck (p. 24): a mutex costs **two context switches** — one to put you to sleep, one to wake you. If the critical section is shorter than that, spinning is cheaper. Longer, sleep.

### The decision table (p. 26) — this WILL come up

| Requirement | Lock |
|---|---|
| Low overhead, short hold | spinlock |
| Long hold | mutex |
| Lock needed in interrupt context | **spinlock — required** |
| Need to sleep while holding | **mutex — required** |

Two rows aren't preferences, they're **rules**. An IRQ handler can't sleep, so it can't use a mutex. Code that sleeps can't hold a spinlock.

### The trap: a spinlock shared with an IRQ handler (p. 29–31)

Now the eye-opener. Your driver's `read()` and its IRQ handler both touch `gbuf`. You use a spinlock in both. Looks right?

```c
rd_func()                           irq_hdlr()
{                                   {
    spin_lock(&slock);                  spin_lock(&slock);   /* spins… forever */
    foo1(gbuf);                         memset(gbuf, ...);
    /* <--- IRQ fires HERE, on THIS CPU */
    bar1(gbuf);                         spin_unlock(&slock);
    spin_unlock(&slock);            }
}
```

Walk it through. `rd_func` holds the lock. The interrupt arrives **on the same CPU**. The handler spins waiting for the lock… but the holder can't run again until the handler *finishes*. The handler never finishes.

**Self-deadlock.** The CPU is frozen. No oops, no message — just a dead core (and eventually a lockup splat from the watchdog).

The fix: in process context, **mask local interrupts** while you hold the lock:

```c
unsigned long flags;

spin_lock_irqsave(&slock, flags);      /* disable local IRQs, save old state, take lock */
foo1(gbuf);
bar1(gbuf);                            /* KEEP IT SHORT — interrupts are off! */
spin_unlock_irqrestore(&slock, flags); /* restore IRQ state exactly as it was */
```

The IRQ handler itself can keep plain `spin_lock()` — Linux runs hard-IRQ handlers with local interrupts already disabled, so nothing on that CPU can interrupt *it*.

<< Why `irqsave` and not `spin_lock_irq`? `spin_unlock_irq()` blindly *re-enables* interrupts. If interrupts were already off when you arrived (your caller disabled them), you just broke your caller. `irqsave` remembers the old state in `flags` and puts it back (p. 31). When in doubt: `irqsave`. >>

And if the sharing is with a **softirq/tasklet** rather than a hard IRQ? `spin_lock_bh()` — disables bottom halves only.

### Try it — find the rules in the real kernel

```
cd ~/Documents/linux
git grep -n "spinlock_t.*alloc_lock" origin/master -- include/linux/sched.h
git grep -n -B2 "spinlock_t.*f_lock" origin/master -- include/linux/fs.h
git grep -c "spin_lock_irqsave" origin/master -- drivers/cpufreq/ | head
```

Notice the kernel style (p. 23): the lock lives **inside the structure it protects**, with a comment saying what it protects — `task_struct->alloc_lock` guards `mm`, `files`, `fs`… the very pointers from Day 1!

And to see these rules *enforced*: `CONFIG_DEBUG_ATOMIC_SLEEP` prints *"BUG: sleeping function called from invalid context"* the moment you sleep under a spinlock. Lockdep (`CONFIG_PROVE_LOCKING`) catches the IRQ self-deadlock before it ever happens.

**Moral:** spin when it's short and you can't sleep; sleep when it's long and you can. Share with an IRQ? `irqsave`.

### Your turn

1. Your IRQ handler and your `ioctl` both update a stats struct. Which lock in each, and which variant in the `ioctl`?
2. Inside `spin_lock()`, you call `kmalloc(size, GFP_KERNEL)`. What's wrong, and what's the minimal fix?
3. Why can't an IRQ handler call `mutex_lock()`? One sentence.
4. On a single-CPU, non-preemptive kernel, `spin_lock()` compiles to almost nothing. So why is the IRQ case still a problem there — and what *does* protect you?
5. Exercise (you write it): in `race.c`, replace the mutex with a spinlock you build yourself from C11 `atomic_flag` (`atomic_flag_test_and_set` in a loop, `atomic_flag_clear` to release). Does it still give 2000000? Compare `time` against the mutex version with 2 threads, then with 16.
