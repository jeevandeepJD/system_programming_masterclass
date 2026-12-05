# Day 3 — When the kernel falls over

Companion reading: Kaiwan Billimoria, *Linux Kernel Debugging* (the printk, oops, ftrace, and KASAN chapters); *Linux Kernel Programming* 2e, the debugging material around printk and the kernel log. Verify symbols against `~/Documents/linux`, `origin/master`. Do not memorize line numbers. They move.

This is Friday's day. No EPYC box required.

## Part 1 — Oops or panic?

A guest dereferences a NULL pointer inside the kernel. The console fills with a trace. The machine is still up. SSH still answers.

Panic?

Think about it for a moment…

**No!** That is an **oops**. The kernel caught a fault in kernel mode, printed the evidence, and tried to keep running. A **panic** is the stop. The kernel has decided this CPU cannot continue.

Ah, the classic mix-up. People say "the kernel panicked" for every splat. Read the first line. It says `Oops:` or it says `Kernel panic`.

What an oops actually prints, top to bottom:

```
BUG: unable to handle page fault for address: 0000000000000000
RIP: 0010:foo_read+0x1a/0x80
Call Trace:
 foo_read
 vfs_read
 ...
```

- The **faulting address** is what the instruction touched. Near 0? A NULL pointer. A heap-looking address? Often a freed object or a bad pointer. Don't guess which until you see the object.
- **RIP** is the instruction that faulted. `foo_read+0x1a/0x80` means 0x1a bytes into `foo_read`, and the function is 0x80 bytes long.
- The **call trace** is who called it. Read from the top function you recognize, not from `entry_SYSCALL_64` at the bottom. The bottom is the door. The top is the room where it broke.

> An oops is a kernel fault the kernel reported. A panic is the kernel stopping the machine.

When does an oops become a panic? The fault happened in a context the kernel cannot unwind (hard IRQ, for example), or `panic_on_oops` is set. Check it:

```
cat /proc/sys/kernel/panic_on_oops
```

`1` means the next oops stops the box. `0` means it prints and tries to continue. Continuing after an oops is not "fine". The kernel is tainted. The next crash is often a consequence, not a new bug.

**Taint flags** sit on that splat (`Tainted:`). An out-of-tree module, an earlier warning, or a previous oops already marked this boot. Say which question the flag answers: "was this a clean tree?"

<< FYI: `dmesg` reads the ring buffer. `printk`, `pr_info`, `pr_err`, `pr_debug` write it. `pr_debug` is compiled out unless you enable dynamic debug. A log level of `KERN_EMERG` is not more true than `KERN_ERR`. It is just louder. >>

### Try it — read a real trace without a crash

You do not need to panic this machine. The shape is already in the log format:

```
sudo dmesg -T | head -20
cat /proc/sys/kernel/panic_on_oops
cat /proc/sys/kernel/tainted
```

`tainted` of `0` means this boot has not been marked. Anything else: `Documentation/admin-guide/tainted-kernels.rst` in the kernel tree decodes the bits.

**Moral:** a trace is evidence. RIP is the instruction. The call trace is who called it. The address is the clue, not the verdict.

### Your turn

1. The machine is still up and SSH works. Oops or panic?
2. RIP is `amd_pstate_update+0x40/0x120`. Where do you open the source, and what does `+0x40` mean?
3. The fault address is `0000000000000010`. NULL, or something else? Say what you check before you answer.
4. Why is "the kernel continued, so the bug is harmless" the wrong conclusion?

## Part 2 — The toolbox, one job each

Nobody remembers fourteen tools by reading a list. Each tool answers **one** question. Ask the question first, then pick the tool.

| You need | Tool | What you get |
|---|---|---|
| Which syscalls a process made | `strace` | The user-side calls and the return values |
| Which kernel function ran | `ftrace`, function graph, `trace-cmd` | The path |
| Where the time went | `perf` | Counters, cycles, a hit list |
| An instruction pointer, not just a total | IBS on AMD, PEBS on Intel | A sample with an IP |
| Find the function | `cscope`, or `git grep` | The definition |
| A dead machine | kdump + crash | A vmcore you can inspect later |
| "Who allocated this and never freed it?" | kmemleak | A leak stack |
| Use-after-free, out of bounds | KASAN | Alloc stack and free stack |
| A data race | KCSAN | The two unsynchronized accesses |
| Undefined behavior | UBSAN | The shift, the overflow, the misaligned load |
| Lock order, IRQ-unsafe lock | lockdep | The bug *before* the deadlock |
| Sleeping in atomic context | `CONFIG_DEBUG_ATOMIC_SLEEP` | "sleeping function called from invalid context" |

**ftrace versus perf.** This one gets asked. ftrace shows the **path**: function A called B called C. perf shows the **cost**: this instruction used the cycles. A path with no cost number does not tell you the regression. A hot function with no path does not tell you who called it. You often need both. You do not start with both.

<< FYI: kgdb is GDB attached to a kernel, usually over a serial line or the network, with a second machine. You do not set it up today. You say: "I would use kgdb if I need to stop the kernel at a line and look at registers, and I have a second machine." crash is what you use on the vmcore after kdump. Different moment. >>

KASAN versus KCSAN, one sentence each. KASAN: this access is outside the object, or the object is already freed. KCSAN: two contexts touched this field without a lock or an atomic, and at least one wrote it. A KASAN report can be a bug that KCSAN will never see, and the other way around.

`git bisect` is not a logger. It is how you find the commit, once you have a repro that is reliably good or reliably bad. No reliable repro, no bisect. You will waste a day.

### Try it — ftrace is already on this kernel

```
cd /sys/kernel/tracing
sudo sh -c 'echo function > current_tracer'
sudo sh -c 'echo kfree > set_ftrace_filter'
sudo sh -c 'echo 1 > tracing_on'
# do something small, then:
sudo sh -c 'echo 0 > tracing_on'
sudo head -20 trace
sudo sh -c 'echo nop > current_tracer'
```

You should see `kfree` entries with a CPU number and a timestamp. That is the path, not the cost. Turn the tracer back to `nop` when you are done. Leaving function tracing on is how you make a laptop feel broken.

**Moral:** name the question, then the tool. ftrace is the path. perf is the cost. KASAN is a bad access. KCSAN is a race.

### Your turn

1. A guest launch fails and `dmesg` is quiet. Which tool first, and why is it not KASAN?
2. `perf top` shows a function at 40%. What do you still not know?
3. lockdep fired. Did the deadlock already happen?
4. Exercise (you write it): `c/hr/d3-bad-regions.c`. Count 4-connected regions of `'1'`. The hidden test is 1000×1000 and one region. A recursive flood fill that deep will blow the stack. `./run.sh d3`.

## Part 3 — The order, then your own bugs

Tools do not debug. The order does.

1. **Reproduce.** Same tree, same command, same guest. If you cannot, you are not debugging yet. You are guessing.
2. **Save the evidence.** `dmesg`, the exact `uname -r`, the commit, the QEMU command line.
3. **Name the subsystem** from the trace or from the last line that printed. Firmware hung before `start_kernel`? That is not a driver bug.
4. **Read the function** at RIP. Then the caller. Then what changed (`git log -S`, or `git bisect` if it used to work).
5. **Fix, then the same repro.** Then the suite you already run: LKP, Avocado, ELVES. A fix you did not re-run is a hope.

Scenarios, the first piece of evidence only:

- Boot never reaches Linux: last line on the **host console** versus the **BMC journal**. That line is the boundary between firmware and the kernel.
- Oops: RIP and the object that was NULL or freed.
- Use-after-free: the KASAN report names the alloc and the free. Read both stacks.
- Leak: kmemleak, or a slab that only grows in `/proc/slabinfo`.
- Deadlock: lockdep, or two tasks stuck in `mutex_lock` on a hung-task trace.
- Soft lockup: a CPU ran in kernel for too long without scheduling. A tight spin, or an IRQ that never returns.
- Hung task: a task slept in `D` state too long. Often a lock, a disk, or a firmware call.
- Probe failure: `probe` returned an error. The device did not bind. The line is in `dmesg`.

### Your two bugs — you fill the blanks

Do not invent a function. An empty blank stays empty until you look it up.

**Bug A, not the SNP launch.** One of: an OpenBMC boot that never reached Linux, or a P-state request that did not move the feedback counter.

```
Symptom:
What I read first:
Last true line / wrong register:
Cause:
How I proved the fix:
```

**Bug B, the SNP launch.** Speak this on Monday, on the EPYC box, after Day 4 parts 3 and 4. The shape is fixed so you do not rebuild it under pressure:

```
Symptom: guest never reached the OS.
Launch ioctls: succeeded / failed?
RMP entries for the launched pages: present / absent?
What the guest fetched:
What OVMF had laid out (region, address or GUID):
Fix:
Proof: attestation, because the measurement covers that layout.
```

**Moral:** reproduce, name the subsystem, read RIP, rerun the same repro. A story without the evidence line is a story the interviewer will puncture.

### Your turn

1. `dmesg` is empty and the host console stopped before `Booting Linux`. Where are you looking next?
2. Why is `git bisect` useless when the failure happens once an hour and you are not sure it is the same bug?
3. Write Bug A in the four lines above, from your notes. If a line is blank, leave it blank.
4. Exercise: the 2D error matrix from the Day 3 plan. `int **`, one checked `malloc` per row, most frequent code, row sums, column sums, free in reverse. Reject a zero dimension. This is pointer practice. It is not a kernel skill. Keep it under an hour.
