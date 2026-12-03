# Day 1 — OS fundamentals, the way it actually works

Companion reading: kaiwanTECH *Kernel Internals 2024* modules 01 (Linux system architecture), 06 (kernel architecture and task structure), 08 (CPU scheduler) under `references/library/training/kaiwantech/kernel-internals-2024/`; *Linux Kernel Programming* 2e, chapters on kernel internals and the CPU scheduler. Verify everything against upstream: `~/Documents/linux`, `origin/master`.

## Part 1 — "So what *is* an OS?"

Let's start with a question you'll definitely be asked, and that most people fumble: *what is an operating system?*

Think about it for a moment. "Software that manages hardware"? True… but that's what a device driver says too. Let's be sharper.

Here's the thing: the CPU doesn't know what a "process" is. It doesn't know what a "file" is. It just fetches an instruction, decodes it, executes it, and moves to the next one. Forever. So where do processes and files come from?

The OS builds them — on top of exactly **four** hardware mechanisms the CPU provides:

1. **Privilege rings** — the CPU runs in ring 0 (kernel) or ring 3 (user). Some instructions (`cli`, `wrmsr`, writing `CR3`) simply fault in ring 3.
2. **The MMU and page tables** — every address your program uses is *virtual*. The MMU translates it using page tables that only the kernel can write.
3. **Controlled entry points** — the IDT (for interrupts and exceptions) and `MSR_LSTAR` (for the `syscall` instruction). User code can't jump into the kernel wherever it likes; it can only enter at doors the kernel set up.
4. **A timer interrupt** — so even a `while(1);` loses the CPU eventually.

> **Hardware provides mechanism. The OS provides policy.**
> An OS is the software that uses privilege, translation, controlled entry and timer interrupts to turn one machine into many isolated, fairly-scheduled processes, and to give them safe access to devices.

That's your 30-second answer. Memorize the shape, not the words.

<< Silly question that isn't silly: "If software contains all the steps, why do we need a CPU — can't memory do it?" No! Memory only *stores* bits. The CPU is the thing that actively fetches, decodes, executes and *changes state*. Software is a recipe; the CPU is the cook. And "decisions" in software? They're just conditional branches — the CPU computes a flag, then jumps or doesn't. >>

**Moral:** an OS isn't magic — it's four CPU features plus a lot of careful bookkeeping.

### Your turn

1. Why can't a user program just execute `cli` to stop all interrupts?
2. Two processes both print `&x` and get the *same* address. How can they hold different values?
3. A process runs `while(1);`. Why doesn't the machine hang?

## Part 2 — Power on to PID 1

"The BIOS activates the hardware and hands addresses to the kernel." That was your own explanation yesterday, and the *direction* is right. Now let's add precision.

```
power on
  → firmware (UEFI)       trains DRAM, finds devices, builds ACPI tables + memory map
  → reads NVRAM            BootOrder → Boot0001 → \EFI\fedora\shimx64.efi
  → shim                   Secure Boot: verifies GRUB with Microsoft-signed + distro keys (MOK)
  → GRUB                   loads vmlinuz + initramfs, passes command line
  → kernel EFI stub        ExitBootServices()  ← firmware steps aside here
  → start_kernel()         memory, scheduler, interrupts, drivers
  → PID 1 (systemd)        user space begins
```

Ah, the classic confusions — let's break them one by one:

- **"Is GRUB inside the BIOS?"** No! GRUB is a file on the EFI System Partition. The firmware only knows *where* to find it because the installer wrote a `Boot####` entry into NVRAM (`efibootmgr -v` shows them). No entry? Firmware tries the fallback path `\EFI\BOOT\BOOTX64.EFI`.
- **"What is shim?"** A small, Microsoft-signed loader. It exists so Linux distros can boot with Secure Boot on, verifying GRUB and the kernel with their own keys. Secure Boot stops unsigned code from running *before* the OS — a bootkit can't hide below your kernel.
- **"Does shim stay active?"** No. Once the kernel calls `ExitBootServices()`, boot-time firmware is gone. What *survives*: runtime services (NVRAM variables, time), the **ACPI tables**, and the **memory map**.
- **"Is RAM loaded before the kernel?"** RAM must be *trained* (timing calibrated) before anything can use it — on Intel by FSP-M, on AMD by the PSP. Only then can firmware load the kernel into it.

> **ACPI** is how firmware describes the platform to the OS: RSDP → XSDT → tables. MADT lists CPUs and interrupt controllers, MCFG gives PCIe config space, DSDT/SSDT carry AML bytecode the kernel *interprets at runtime* (ACPICA). `_CPC` is where your P-state work lives.

<< BSP has two meanings — know both! **Bootstrap processor**: the one CPU that runs firmware and early kernel; the others (APs) are woken later with INIT-SIPI-SIPI (or `SVM_VMGEXIT_AP_CREATE` under SEV-SNP). **Board support package**: the vendor's firmware + drivers + device description for an embedded board. >>

### Try it

```
efibootmgr -v                       # your NVRAM boot entries
sudo dmesg | grep -i -m5 'e820\|BIOS-provided'   # the memory map firmware handed over
ls /sys/firmware/acpi/tables/       # ACPI tables, still alive after boot
```

**Moral:** firmware describes, bootloader loads, kernel takes over — and ACPI plus the memory map are the baton that gets passed.

### Your turn

1. What is the very last thing the kernel does before PID 1 runs in user space?
2. Who writes the `Boot0001` entry, and when?
3. Name two things that survive `ExitBootServices()`.

## Part 3 — Follow one `read()` all the way to the disk

"I have a feeling I'm missing something." You said that yesterday — so we traced one syscall from your C code to the hardware. Let's replay it.

```c
read(fd, buf, 4096);
```

What does the CPU actually do?

```
user:   read()  →  libc puts nr=0 in rax, executes `syscall`
CPU:    ring 3 → ring 0, jumps to address in MSR_LSTAR
kernel: entry_SYSCALL_64 → do_syscall_64 → ksys_read → vfs_read
        → filemap_read        page cache hit? copy and return. miss? ↓
        → btrfs               which disk block holds this file offset?
        → submit_bio → blk-mq → virtio_queue_rq
        → vp_notify           iowrite16 to a doorbell register  ← talking to "hardware"
device: DMA data into RAM, raise MSI-X interrupt
kernel: vring_interrupt → completion → try_to_wake_up(your task)
        copy to user: stac; rep movsb; clac
user:   read() returns 4096
```

Don't take my word for it — you proved it on your VM:

```
sudo grep -w entry_SYSCALL_64 /proc/kallsyms     # compare with MSR_LSTAR (rdmsr 0xc0000082)
```

They matched. That door is real.

<< Why `stac` / `clac`? SMAP: the kernel is normally *forbidden* from touching user pages, to stop exploits. `stac` opens the window for exactly the copy, `clac` slams it shut. >>

**Moral:** every layer you learn — VFS, page cache, block layer, driver, interrupt — is one hop of this one path.

## Part 4 — From C to the bytes the CPU runs

"Even the kernel needs a compiler, right?" Yes — **at build time**, not at run time.

- `gcc` turns C into machine code; `ld` links it into `vmlinux`; it's compressed into `vmlinuz` (bzImage) in `/boot`.
- At boot, a small uncompressed stub decompresses the kernel into RAM and jumps in. From then on: pure machine code. No compiler anywhere.
- The kernel's C is special: **no libc** (it *is* what libc stands on), inline `asm` for `wrmsr`/`cli`, `-mno-red-zone`, no FPU in normal code.

> A **binary** is a file of machine code plus metadata telling the loader where to put it. On Linux the format is **ELF**: header (entry point), program headers (map this at that address, these permissions), and sections — `.text` code, `.data`/`.bss` globals, `.rodata` constants.

### Try it

```
cat /proc/version                   # which gcc built your running kernel
file 03-clone-sharing               # ELF 64-bit LSB executable, x86-64
nm 03-clone-sharing | grep counter  # B counter  → it lives in .bss
objdump -d 03-clone-sharing | less  # search /main — the real bytes
```

When you run it, `execve()` → `load_elf_binary()` reads those program headers and builds VMAs in a fresh `mm`. The file on disk *becomes* an address space.

**Moral:** compiler before, CPU during. The kernel is just a very important ELF file.

## Part 5 — Process, thread, and the mighty `task_struct`

Quick puzzle. You call `fork()`. You call `pthread_create()`. How many kinds of object does the kernel create?

…

**One.** Both are a `struct task_struct`. Linux has no separate "thread" object!

So what makes a thread a thread? *What its pointers point to.* `task_struct` doesn't contain the address space or the fd table — it **points** to them:

```c
struct task_struct {
    ...
    struct mm_struct      *mm;       /* address space          */
    struct files_struct   *files;    /* fd table               */
    struct fs_struct      *fs;       /* cwd, root              */
    struct sighand_struct *sighand;  /* signal handlers        */
    struct signal_struct  *signal;   /* thread-group state     */
    const struct cred     *cred;     /* uid, gid, capabilities */
    ...
};
```

And this is why we did the pointer quiz first (you got 10/10 — the foundation is solid). Every one of those is an **alias with a refcount** or a **fresh copy**, decided by clone flags in `copy_process()` (`kernel/fork.c`):

| Field | Flag | Flag set → share | Flag clear → copy |
|---|---|---|---|
| `mm` | `CLONE_VM` | `mmget()`, same page tables | `dup_mm()`, COW |
| `files` | `CLONE_FILES` | `files->count++` | `dup_fd()` |
| `fs` | `CLONE_FS` | `fs->users++` | `copy_fs_struct()` |
| `sighand` | `CLONE_SIGHAND` | refcount++ | copy |
| `signal` | `CLONE_THREAD` | same thread group | new process |

`pthread_create` = `CLONE_VM | CLONE_FS | CLONE_FILES | CLONE_SIGHAND | CLONE_THREAD`. `fork` = none of them.

> **`mm` (`struct mm_struct`)** is the address space: the top-level page table (`pgd`, loaded into `CR3`), the list of VMAs (code, data, heap, stack, mmaps), and refcounts (`mm_users`, `mm_count`). Kernel threads have `mm == NULL` and borrow `active_mm`.

### You proved it yourself

Your `c/03-clone-sharing.c`: child sets `counter = 42`, parent prints… **0**. Why? `fork` copied `mm`. The pages were shared copy-on-write; the child's write faulted and got a private page. The parent's page never changed.

```
cat /proc/self/maps     # each line = one VMA of this cat's mm
```

<< And who frees a shared `mm`? Nobody "owns" it. Each user holds a reference; `mmput()` drops one; the last drop frees it. Same idea as your quiz: aliases are safe only when lifetime is reference-counted. >>

**Moral:** a thread is just a task whose pointers point to *someone else's* objects.

### Your turn

1. `fork()` vs `pthread_create()`: what happens to `mm`, `files`, `signal` in each?
2. Why does freeing the parent's `mm` never cause use-after-free in a thread?
3. Exercise (you write it): Task 2 — replace `fork()` with `clone(child_fn, stack + 65536, CLONE_VM | SIGCHLD, NULL)`. Predict the parent's `counter` first.

## Part 6 — Who hands out the PID?

The kernel, inside `copy_process()` → `alloc_pid()` (`kernel/pid.c`).

- Cyclic: next free number after the last one. That's why your parent and child were 3417816 and 3417817.
- Limit: `/proc/sys/kernel/pid_max`; wrap restarts at 300 (`RESERVED_PIDS`).
- Namespaces: one `struct pid` can carry a different number per PID namespace — PID 1 inside a container, 50213 on the host.
- `getpid()` returns the **TGID** (thread-group leader). `gettid()` returns *this* task's own ID.

### Try it

```
cat /proc/sys/kernel/ns_last_pid; cat /proc/sys/kernel/ns_last_pid
```

It went up — each `cat` was a new process!

## Part 7 — Where does a process live while it runs?

Here's the eye-opener: **the CPU never "holds" a process.** It holds *one task's registers*. Everything else is in RAM.

| In RAM (always) | On the CPU (only while running) |
|---|---|
| `task_struct`, 16 KB kernel stack, saved `pt_regs` | `RIP`, `RSP`, general registers |
| `mm_struct` and page tables | `CR3` → this task's page tables |
| user pages: code, `counter`, heap, stack | per-CPU `current` → this `task_struct` |

### The context switch

```
timer IRQ / blocking call → enter kernel, user regs saved on kernel stack
schedule()                → pick next task
context_switch()
   switch_mm()            → write CR3   (SKIPPED if same mm — threads!)
   switch_to()            → swap kernel RSP + callee-saved regs, update current
return to user            → restore regs; task continues as if nothing happened
```

Why is a thread switch cheaper? Same `mm` → no `CR3` write → no TLB flush. That's the whole answer.

**Moral:** a process is data in RAM; "running" just means its registers are loaded.

## Part 8 — fork, exec, wait: the shell's three-step dance

How does bash run `ls`? Exactly this:

```c
pid_t p = fork();                         /* 0 in child, child pid in parent, -1 error */
if (p < 0) { perror("fork"); exit(1); }
if (p == 0) {
    char *args[] = {"ls", "-l", NULL};    /* argv[0] = name, NULL-terminated */
    execvp(args[0], args);                /* returns ONLY on failure */
    perror("execvp"); _exit(127);
}
int st;
waitpid(p, &st, 0);                       /* sleep until that child exits */
if (WIFEXITED(st))   printf("exit %d\n", WEXITSTATUS(st));
if (WIFSIGNALED(st)) printf("killed by %d\n", WTERMSIG(st));
```

Headers: `<unistd.h>` (fork, exec*, getpid), `<sys/wait.h>` (waitpid), `<stdlib.h>` (exit). No universal header in C — `man 2 fork` shows the `#include` in its SYNOPSIS.

The `exec` letters: **v** = argv array, **l** = list, **p** = search `$PATH`, **e** = pass your own env.

> **`execve`** keeps the task: same `task_struct`, same PID, same parent, open fds (unless `O_CLOEXEC`). It *replaces* the `mm` (built fresh from the ELF) and resets signal handlers. Between `fork` and `exec`, the child can `dup2()` — that's how `ls > out.txt` works.

<< Why `_exit` and not `exit` in the child after a failed exec? `exit` flushes stdio buffers — which the child *copied* from the parent at fork. Flush them twice and you print things twice! >>

### Zombies — define this one carefully

> A **zombie** has exited, but its parent hasn't called `wait` yet. `do_exit()` already freed its `mm`, files and the rest; only a tiny `task_struct` remains, holding the PID and exit status (`EXIT_ZOMBIE`, shown as `Z`/`<defunct>`).

You can't kill a zombie — it's already dead! Fix: parent calls `wait`, or parent dies. Zombies use no CPU, but they hold PIDs — enough of them and `fork()` fails.

An **orphan** is a living child whose parent died first. It's reparented to PID 1 (or a subreaper), which reaps it.

### Try it

```
(sleep 1 & exec sleep 30) & sleep 2; ps -o pid,ppid,stat,cmd --ppid $!
```

See the `Z`? The inner `sleep 1` died; its new parent `sleep 30` never waits.

**Moral:** `fork` copies, `exec` replaces, `wait` collects. Forget the third and you breed zombies.

### Your turn

1. After `execve`, does the PID change? What happens to an fd without `O_CLOEXEC`?
2. Why must `cd` be a shell built-in?
3. Exercise (you write it): `c/04-fork-exec.c` — fork, child `execvp`s `ls -l`, parent prints `child exited with N`. Then try `nosuchcmd` and watch N change.

## Part 9 — Scheduling, names only

**Preemptive**: the kernel can take the CPU away (timer IRQ). **Non-preemptive**: a task runs until it blocks or yields. Linux is preemptive.

Know the textbook names and one flaw each — no formulas:

| Policy | Flaw |
|---|---|
| FCFS | convoy effect — one long job stalls everyone |
| Round robin | quantum too small → switch overhead; too big → FCFS |
| Priority | starvation of low priority |
| SJF | needs to know the future |

Linux's answer for normal tasks is a **fair** run queue (CFS, now EEVDF): track how much CPU each task got, run the one that's owed the most. Not SJF.

```
chrt -p $$          # your shell's policy: SCHED_OTHER
cat /proc/$$/sched | head
```

**Moral:** name the policy, name its flaw, and point at fairness as Linux's choice.

## Revision card (notes closed)

- OS = four mechanisms (rings, MMU, entry points, timer) + policy.
- Boot: UEFI → NVRAM entry → shim → GRUB → kernel → `ExitBootServices` → PID 1. ACPI and the memory map survive.
- `read()` → `syscall` → `MSR_LSTAR` → VFS → page cache → fs → block → virtio doorbell → DMA → MSI-X → wake → copy.
- Process and thread are both `task_struct`; clone flags decide share-with-refcount vs copy.
- `mm` = page tables + VMAs. `fork` copies (COW), `CLONE_VM` shares.
- Context switch: save regs, `switch_mm` (CR3, skipped for threads), `switch_to`, restore.
- Zombie: exited, not yet waited for. Orphan: parent died, adopted by PID 1.
