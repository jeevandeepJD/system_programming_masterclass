# Intel OS Development Engineer — 15-day plan

Interview: Friday 18 December 2026, with Kumar Kaushlendra (moved from 9 December).
Days: Wednesday 2 December through Thursday 17 December. Days 1–7 are the first pass; Days 8–15 are proof and repair.
Progress and the resume point: `TRACKER.md` in this folder. Pull before a session, push after.
Your hours:

- Weekdays: office 10:00 am–6:00 pm. Study in the gaps. The office blocks are reading, recall, and the HackerRank problem, the things that survive an interruption. Do them in order, as gaps appear.
- Every day: 7:00–10:00 pm, full. Spoken answers, the day’s C task, and revision live here.
- Friday: half day. The afternoon blocks below assume you are free from about 2:30 pm. If the free half is the morning instead, move those blocks there.
- Saturday and Sunday: full days.
- Early morning: optional. Nothing depends on it. If you get one, re-read that day’s office blocks.

Two C programs each day:

- the day’s own C task, inside the schedule below;
- one HackerRank-style problem in `c/hr/`, 35 minutes: an office gap on weekdays, the slot shown on Friday and at the weekend. Fill in the function, then `./run.sh dN`. It builds with `-O2`, gives each test 2 seconds, and prints PASS, WRONG, TLE, or CRASH like HackerRank. `./run.sh dN 03` shows the diff for one test. `ASAN=1 ./run.sh dN` adds the sanitizers. Do not open `d7` before Tuesday.

Paste one session into the work-laptop AI with this instruction:

> Teach only this session. Use the mechanism in the block as the source of truth. Ask me to explain it back in thirty seconds, then for five minutes. Interrupt vague answers. Do not invent projects, files, or functions that are not written here.

## Facts that override a generic answer

- Kernel work starts February 2024 at Infobell, contracted to AMD. IBM (November 2022–July 2023) was production Linux, not kernel patches. August 2023–February 2024 was the embedded course. Do not say “3+ years of kernel development.” Total professional time is about three and a half years. Kernel time is about two years and nine months.
- There is no multithreaded Linux kernel project and no heap memory manager on the resume. Do not prepare those. The projects are the SNP port, the firmware launch bug, the P-state integration, OpenBMC bring-up, and distro backports.
- You ported and integrated. You did not write KVM or `amd-pstate` from scratch. If you cannot name a file, say what you measured. Do not invent a symbol.
- `schedutil` chooses a target. `amd-pstate` writes the CPPC desired register. The CPU picks the frequency. Do not describe a userspace policy daemon as the normal path.
- C-states are idle. P-states are performance while the core is running.
- `volatile` is not a lock and not a memory barrier.

## The interviewer

Most likely Kaushlendra Kumar, Power & Performance Architect at Intel Bengaluru since 2016 (before that STLinuxTV kernel framework at ST, DSL firmware, ARM codec work). Upstream since 2025: `cpupower`, `turbostat`, `x86_energy_perf_policy`, `intel_idle`, ACPI `cpufreq`, RAPL for Nova Lake, the C-state residency PMU for Panther Lake, Intel telemetry and PMT, int340x thermal, ACPI fixes. Most of his patches are error-path, leak, mask, and comparator bugs found by reading code.

So: P-state is the project he will push on, measured with his tools. Validation and backports come next. SNP he will likely take at overview depth. Expect “find the bug in this snippet.”

Masterclass sections, if that tree is on the machine: skip Weeks 1–7. Named files below are under `system_programming_masterclass/`. Linux 6.12 names are from commit `adc218676eef`.

---

# Day 1 — Wednesday 2 December — OS fundamentals

Goal: process, thread, context switch, syscall shape, and the lock choice. Scheduling formulas are names, not the day’s center.

## Office gap 1, 60 min — OS architecture

Cover: OS versus kernel, monolithic versus microkernel, user mode versus kernel mode, rings, three entries into the kernel.

Say: the kernel is the privileged part. Linux is monolithic: filesystems and drivers run in kernel mode in the same address space, separated by convention and locks. User code is ring 3. A system call, a fault, or an interrupt enters ring 0 on a kernel stack. A microkernel moves servers to user mode and pays a crossing for each service. Linux did not.

System call, first version: number in `rax`, arguments in `rdi`, `rsi`, `rdx`, `r10`, `r8`, `r9`, `syscall` instruction, kernel stack, table dispatch, result in `rax`. A pointer argument is a user virtual address. The kernel copies it. It does not trust it.

Interrupt versus exception: an exception comes from the instruction stream (a page fault is a fault; the instruction has not retired). An interrupt comes from a device or another CPU. A system call on modern x86 is the `syscall` instruction, not a hardware IRQ.

Masterclass: `08-user-mode-syscalls-and-ipc/sections/day-001-ring3-gdt-tss-iret.md`.

## Office gap 2, 30 min — process and thread

A process is a `task_struct`: pid, `mm`, files, credentials, signal state, kernel stack. The ELF file is not the process. A thread is another `task_struct` sharing `mm`. It has its own stacks and registers. `pthread_create` is `clone` with the flags that share the address space. Kernel threads are `task_struct`s with no user `mm`. User threads are the pthread ones.

Masterclass: `10-linux-processes-and-signals/sections/day-001-process-mental-model.md` and `11-threads-and-concurrency/sections/day-001-threads-processes-clone-stacks-tls.md`.

## Office gap 3, 35 min — C practice, HackerRank style

`c/hr/d1-min-time.c`: binary search on the answer. The Cisco timeout came from this pattern. Condition met: `hi = mid`. Not met: `lo = mid + 1`. The sum overflows `long long` unless you stop once it reaches `m`.

## 7:00–7:40 pm — fork, exec, wait, zombie, context switch

`fork` duplicates the task. Pages stay shared until a write (copy-on-write). `execve` replaces the address space and keeps the pid. `wait` collects the exit word. A zombie has exited and has not been waited for. An orphan is reparented, usually to init. The zombie is the one to define carefully.

Context switch: save the outgoing registers and stack pointer, switch the kernel stack, write CR3 if the `mm` changes, restore the incoming registers. The scheduler already chose the next task. A thread switch inside one process does not change CR3. That is why it is cheaper.

Masterclass: week 10 days 2 and 3; `15-linux-scheduler-evolution/sections/day-003-runqueue-switch.md`.

## 7:40–8:10 pm — scheduling, names only

Preemptive: the kernel can take the CPU away. Non-preemptive: the task runs until it blocks or yields. Linux is preemptive. Know FCFS, round robin, priority, and SJF as textbook names and one flaw each (convoy effect, RR quantum, starvation, SJF needs the future). Do not derive formulas. The Linux policy you should be able to point at is a fair run queue, not SJF.

## 8:10–8:50 pm — synchronization

Race: two contexts update the same data and the result depends on the interleaving. Critical section: the code that touches that data.

Mutex: sleeps, has an owner task, process context only. Spinlock: busy-waits, owner is the CPU, so that CPU must not sleep and must not take an interrupt that wants the same lock. `spin_lock_irqsave` disables local IRQs for that window. Semaphore: a count, not an owner like a mutex. Atomic: one counter or flag, not a multi-field structure.

Deadlock needs mutual exclusion, hold and wait, no preemption of the resource, and circular wait. The fix you describe is a lock order.

Priority inversion, one sentence: a low-priority holder of a sleeping lock delays a high-priority waiter. Priority inheritance boosts the holder. Do not spend longer than that.

`volatile` does not make this correct.

## 8:50–9:10 pm — IPC, one sentence each

Pipe: byte stream, related processes, no message boundaries. FIFO: a pipe with a name. Shared memory: same frames in two address spaces, you still need a lock. Message queue: bounded messages, copy. Signal: an async event, not a data path. Socket: local or network, the IBM work used this for connectivity, not as a kernel networking project.

## 9:10–10:00 pm — C: one scheduler, then revision

Implement FCFS or round robin, not both. Each process has id, arrival, burst. Print order, waiting time, turnaround, average waiting. Structures and arrays. `-Wall -Wextra`. Edge: all arrive at 0; one process; arrival after the CPU goes idle.

Then, notes closed: process versus thread, context switch, mutex versus spinlock, syscall flow.

Ninety-second intro, once:

> I have done Linux kernel work since February 2024 at Infobell, on AMD EPYC trees from 5.10 through 6.8. The work is downstream ports and platform enablement: SEV-SNP on openEuler 6.6, the amd-pstate and CPPC path, and RAS, perf, and paging for those distros. Before that, nine months of production Linux at IBM, then an embedded course. I debug across QEMU, KVM, and firmware, then prove the fix with a repro or with LKP, Avocado, or ELVES.

---

# Day 2 — Thursday 3 December — C, system calls, kernel execution

Goal: pointers, the `read` path, and why interrupt context cannot sleep. A character driver is the vocabulary, not a project you claim.

## Office gap 1, 60 min — C memory model

Pointers, `*` versus `+`, `p[i]` means `*(p + i)`, pointer decay of an array argument, `sizeof` on an array versus on a pointer. Stack dies when the function returns. Heap lives until `free`. `malloc` does not zero. `calloc` does. `realloc` may move. `free` twice, use after `free`, and returning a local address are the three bugs.

`const int *p` and `int * const p`. `volatile` means the compiler must actually load and store. It is not atomic. Struct padding is alignment. A function pointer is how a `file_operations` table works.

Rewrite `find_byte` and `mem_copy` in `c/00-pointers.c` with `*` and `++`, no `[]`. Return the original `dst`. The program must print `ok`.

Masterclass: `03-c-toolchain-and-startup/sections/day-001-pointers-arrays-and-strings.md` and `day-002-structures-unions-and-function-pointers.md`.

## Office gap 2, 30 min — file descriptors and one syscall

`open`, `read`, `write`, `close`. The fd is an index into the process file table. The table entry points at a kernel open-file object, which has the offset and the `file_operations`. `read` can return a short count. Blocking waits. Non-blocking returns `EAGAIN`. `select`, `poll`, and `epoll` wait for readiness. Know epoll as the one that scales. `ioctl` is a device-specific command on an fd. `mmap` maps the object into the address space. Monday’s memory day is the page fault under that mapping. Today, say what the syscall is.

`fork` / `exec` / `wait` you already said yesterday. `pthread_create` / `pthread_join`, mutex, condition variable: the waiter loops on the predicate.

Masterclass: `12-linux-io-and-readiness/sections/day-001-descriptors-open-files-and-offsets.md` and `day-002-read-write-short-io-and-nonblocking.md`.

## Office gap 3, 35 min — C practice, HackerRank style

`c/hr/d2-distinct-window.c`: sliding window with a count array. O(n), because 10^5 codes make the double loop time out. `k = 0` is a hidden test.

## 7:00–7:40 pm — kernel tree and modules, at interview depth

You should be able to point at `kernel/`, `mm/`, `arch/x86/`, `drivers/`, `fs/`, `virt/kvm/`. A module has `module_init` and `module_exit`. `insmod`, `rmmod`, `lsmod`. `printk` goes to the kernel log; `dmesg` reads it. A parameter is `module_param`. An exported symbol is visible to other modules. `_GPL` exports are for GPL modules.

Do not spend the hour compiling a kernel. If headers exist, a hello module that prints on init and exit is enough. If they do not, draw `module_init` on paper.

## 7:40–8:30 pm — kernel memory and context

`kmalloc` is physically contiguous, small, slab on top of the buddy allocator. `vmalloc` is virtually contiguous and can be physically scattered. `GFP_KERNEL` may sleep. `GFP_ATOMIC` must not, and it can fail. Process context may sleep. Hard IRQ, softirq, and any path that holds a spinlock are atomic. `mutex_lock` there is a bug. Defer with a workqueue. `copy_from_user` and `copy_to_user` are the checked copies. The kernel stack is small. Do not put large arrays on it.

The kernel linked list is `list_head`: the node is embedded in the object, and `container_of` recovers the object.

Masterclass: `13-virtual-memory-faults-and-reclaim/sections/day-005-physical-pages-zones-buddy-and-numa.md` (allocator half only) and `14-kernel-entry-contexts-and-interrupts/sections/day-006-preemption-atomic-context-and-sleepability.md`.

## 8:30–8:50 pm — character driver, the map only

Device number, `cdev`, `file_operations` (`open`, `read`, `write`, `release`, `unlocked_ioctl`), `cdev_add`, and the reverse on the way out. procfs is for kernel status. sysfs is the device model, one value per file. Your P-state work shows up in cpufreq sysfs, not as a character device. Say that.

## 8:50–9:40 pm — C: command processor

INSERT, DELETE, SEARCH, DISPLAY on a linked list or a dynamic array. Reject a bad command. Free everything. `-Wall -Wextra`. This is double pointers if you pass `node **` to update the head.

## 9:40–10:00 pm — revision, notes closed

Syscall versus libc wrapper. `kmalloc` versus `vmalloc`. Process context versus interrupt context. Why a hard IRQ cannot sleep.

---

# Day 3 — Friday 4 December — debugging, and the first real bug

Goal: read a trace, and tell one AMD bug with evidence. The tool list is “when I would reach for it,” not a product tour.

## Office morning — nothing new

If a gap appears, re-read Thursday’s revision line and say the `read` path once.

## 2:30–3:20 pm — logs, oops, panic

`printk`, `pr_err`, `pr_info`, `pr_debug`. Levels. `dmesg`. An oops is a fault the kernel caught and printed: RIP, the faulting address, the call trace, and taint flags. A panic stops the machine. Read the trace from the top function that is yours or from the first function you recognize. A NULL dereference is a load or store near address 0. Symbol names come from `kallsyms`. A taint flag means the kernel was marked by an external module, a warning, or a prior oops. Say which question it answers.

## 3:20–4:00 pm — tools, one use each

- `strace`: user-space syscalls.
- GDB: user process, or a kgdb session if you have a second machine. You do not need to set kgdb up today.
- `ftrace` / function graph / `trace-cmd`: which kernel function ran.
- `perf`: counters, cycles, where time went. IBS is AMD’s sampler. PEBS is Intel’s.
- `cscope` or an index: find the function.
- crash and kdump: inspect a vmcore after a panic. You name them. You do not have to produce a vmcore today.
- lockdep: lock-order and IRQ-unsafe lock bugs.
- KASAN: use-after-free and out-of-bounds in kernel builds that enable it.
- KCSAN: data races.
- kmemleak: kernel allocations never freed.
- UBSAN: undefined behavior.

ftrace versus perf: ftrace shows the path. perf shows the cost.

Masterclass: `16-kernel-synchronization-memory-ordering-and-rcu/sections/day-007-lockdep-kcsan-rcu-stalls-and-debug-report.md` for lockdep and KCSAN only.

## 4:15–4:50 pm — C practice, HackerRank style

`c/hr/d3-bad-regions.c`: grid flood fill with an array queue. A recursive fill crashes the stack on the 1000 x 1000 test. When it does, read the CRASH line like a trace: which call ran out of room, and why.

## 7:00–8:00 pm — how you actually debug

Order: reproduce, save `dmesg` and the exact tree, find the subsystem from the trace, read the function, check what changed (`git log`, `git bisect` if it used to work), fix, rerun the same repro, then the regression suite you already use (LKP, Avocado, ELVES).

Scenarios, one sentence of first evidence:

- Boot panic: last line on the console, firmware versus kernel.
- Oops: RIP and the object that was NULL.
- Use-after-free: KASAN report names the alloc and the free.
- Leak: kmemleak or a growing slab in `/proc/slabinfo`.
- Deadlock: lockdep, or two tasks stuck in `mutex_lock` in the hung-task trace.
- Soft lockup: a CPU spent too long in kernel without scheduling. Often a spin or a stuck IRQ.
- Hung task: a task slept in D state too long.
- Probe failure: the driver’s `probe` returned an error. `dmesg` has the line. The device did not bind.
- Guest launch failure: this is your SNP bug. Do not use a toy example for it.

Error paths, the kind of bug the interviewer fixes upstream. Ten minutes of this hour:

- Unwind with `goto` labels in reverse order of setup. Every step that succeeded before the failure is undone, nothing after it.
- Know what the function returns on failure: `ERR_PTR` or `NULL`. `PTR_ERR_OR_ZERO(p)` is 0 for `NULL`, so `if (!PTR_ERR_OR_ZERO(clk))` lets `NULL` through. `IS_ERR_OR_NULL` does not. That was his `arch_topology` fix.
- A sysfs `show` uses `sysfs_emit()`, which knows the page size. `sprintf()` does not.
- Parse with `kstrtouint()`, which returns an error on bad input or overflow. `simple_strtoul()` does not.
- `udelay()` busy-waits and is legal in atomic context. `usleep_range()` sleeps, so process context only, and it frees the CPU for longer delays.
- A `qsort` comparator returns the sign, not a difference that can overflow.
- A fix carries `Fixes: <sha>` and `Cc: stable` when it should be backported. A backport to an older tree adjusts context. That is the same work as your distro trees.

`git bisect`: good, bad, it checks out a midpoint, you test, you mark, it narrows the commit. You need a reliable repro.

## 8:00–8:50 pm — two resume bugs, spoken

1. SNP guest launch. Symptom, successful launch ioctls, RMP entries present, guest fetches that did not match the OVMF layout, fix, attestation. Write the missing firmware fact in the margin if you now remember the region or GUID.
2. One other: an OpenBMC boot that never reached Linux, or a P-state request that did not move the feedback counter. Symptom, what you read, cause, how you proved the fix.

If the second one is fuzzy, say so in your notes. Do not invent a panic you did not debug.

## 8:50–9:40 pm — C: 2D error matrix

Allocate `int **` with a checked `malloc` per row. Find the most frequent code. Row sums and column sums. Free in reverse. Reject zero or negative dimensions. This is double-pointer practice, not a kernel skill. Keep it inside the hour.

## 9:40–10:00 pm — revision

Explain an oops from the top of the trace. ftrace versus perf. When KASAN versus KCSAN. Then story 1 once, notes closed.

---

# Day 4 — Saturday 5 December — KVM and SEV-SNP

Goal: the port and the launch bug at the level of data structures.

## 9:00–9:40 am — virtualization shape

KVM is a kernel module. On EPYC it uses SVM: `VMRUN`, a VMCB. Intel VT-x uses `VMLAUNCH` / `VMRESUME` and a VMCS. QEMU is the userspace process: it allocates memory, loads firmware, and issues ioctls (`KVM_CREATE_VM`, `KVM_CREATE_VCPU`, `KVM_RUN`) on `/dev/kvm`. KVM runs the guest. Libvirt is a management layer above QEMU. You have used libvirt. You do not need its internals.

A VM exit leaves guest mode because of an I/O instruction, a fault the hypervisor must handle, an interrupt, or a hypercall. It is not a process context switch. The hypervisor’s kernel path runs, then `VMRUN` again.

Type 1 versus type 2 is a textbook split. Say: KVM executes in the kernel; QEMU is the user process that owns the devices and the launch. Do not call the whole stack “type 2” and stop.

Nested paging: the guest’s page tables translate guest virtual to guest physical. NPT (AMD) or EPT (Intel) translates guest physical to host physical. Shadow page tables are the older software alternative. A nested page fault is an NPT miss, handled by KVM, not by the guest.

## 9:40–10:20 am — addresses and the IOMMU

Guest virtual, guest physical, host physical. The TLB caches translations. After a page-table change the matching TLB entry is invalidated. The IOMMU translates device DMA. A guest physical address is not a legal DMA address unless the IOMMU maps it. AMD-Vi is AMD’s IOMMU. VT-d is Intel’s.

Private versus shared is the SNP split. Draw it before the next block.

## 10:20–11:20 am — SEV, SEV-ES, SNP

SEV encrypts guest RAM with a key the hypervisor does not hold. SEV-ES also encrypts register state. The hypervisor sees guest GPRs through the GHCB, a shared page with a defined layout, used for `VMGEXIT`. SNP adds integrity. The reverse map table records, per 4K page, hypervisor versus guest-ASID ownership, and whether the page is immutable. The hypervisor cannot silently alias a guest page. A bad RMP update is an RMP failure on VM exit, or a guest fault that looks like corruption.

SNP page state you should say: the page is hypervisor-owned, or it has been assigned to the guest and measured, or it is shared. Reassignment is an explicit transition, not a store.

The AMD Secure Processor measures the launch. The attestation report is that measurement plus platform identity. If you move a measured page, the report changes.

`guest_memfd` backs private memory. It is not mapped into the host like normal guest RAM. `KVM_MEMORY_ATTRIBUTE_PRIVATE` marks a guest physical range. Making it private updates the RMP. Shared memory is the GHCB and anything the guest and host agree is not secret. Private to shared: the guest asks, KVM updates the attribute, the RMP entry goes back to the hypervisor, the contents are no longer secret.

Your port: openEuler OLK-6.6 already had live migration and Hygon CSV. You adapted the upstream private-memory and `guest_memfd` path onto that tree and kept those paths working. Across 5.10–6.8 the same idea had to match the distro’s KVM, not current upstream line-for-line.

Intel names, offered by you: TDX, Secure EPT instead of the RMP, `TDCALL` instead of a GHCB `VMGEXIT`. You have not shipped TDX.

Write down the files and fields you actually touched. If the list is short, the list is short.

## 11:20–11:35 am — break

## 11:35 am–12:20 pm — launch failure

`SNP_LAUNCH_START`, `SNP_LAUNCH_UPDATE` (encrypt, RMP, measure), `SNP_LAUNCH_FINISH`, guest reset into OVMF. OVMF must place the CPUID page, the secrets page, and the measured regions where the launch and the guest agree.

Your evidence: launch ioctls succeeded, RMP entries were present, the guest’s first fetches did not match that firmware map. The fix aligned the EDK2 layout. Attestation checked it because the measurement covers the layout.

Fill in: which region, which address or GUID, what the guest fetched. Empty brackets are the thing you look up before Monday, not a story you invent.

## 12:20–1:10 pm — C: block states

An array of blocks: address, size, state `PRIVATE` or `SHARED`. Allocate, release, reject a bad transition (private to private, free to shared without an owner, double free). Print the table. Bitmask the state if you want the bitwise practice. No `malloc` per operation after the initial array.

## 1:10–2:30 pm — lunch

Away from the screen.

## 2:30–3:05 pm — C practice, HackerRank style

`c/hr/d4-merge-ranges.c`: sort, then merge the private ranges. Ranges that touch also join. A `qsort` comparator that returns `a->l - b->l` as an `int` truncates the difference and sorts wrong. Return `(x > y) - (x < y)`.

## 3:15–4:30 pm — fill the empty brackets

From your own commits, notes, and work tree, not from memory: the SNP files and fields you touched on OLK-6.6, and the launch-bug firmware region, address, or GUID. If a bracket stays empty, it stays empty, and you say so in the interview.

## 4:30–5:30 pm — upstream code walk, SNP launch

In `~/Documents/linux` (`origin/master`), follow one path: `snp_launch_update()` in `arch/x86/kvm/svm/sev.c` calls `kvm_gmem_populate()` in `virt/kvm/guest_memfd.c`, which calls back into `sev_gmem_post_populate()`, which calls `rmp_make_private()` in `arch/x86/virt/svm/sev.c`. Read `snp_launch_start()` and `snp_launch_finish()` beside it, and `kvm_gmem_get_pfn()` for how a private fault finds its page. Then find the same functions in your OLK-6.6 tree and note what differs.

## 7:00–8:00 pm — say both SNP stories

Five minutes for the port. Three minutes for the launch bug. Notes closed.

## 8:00–9:00 pm — catch-up

Redo the one weekday block that went vague. Write which one first.

## 9:00–10:00 pm — revision, Days 1 to 3

Notes closed: the revision lines from Wednesday, Thursday, and Friday, out loud.

---

# Day 5 — Sunday 6 December — drivers, CPPC, P-state

Goal: the five-minute P-state story, with the Intel register beside it.

## 9:00–9:50 am — device model, only what a cpufreq driver uses

Bus, device, driver. A platform driver binds on an ACPI id. `probe` finds `_CPC`, registers with cpufreq, creates sysfs. `remove` reverses it. PCI is a different bus: configuration space, BAR, enumeration. Your P-state driver is not a PCI `probe` of a NIC.

Interrupt reminder: top half acknowledges and must not sleep. Softirq and tasklet stay atomic. A workqueue may sleep. MMIO is a load or store to a mapped register. An I/O port is `in` / `out`. An MSR is `rdmsr` / `wrmsr`, privileged. DMA needs a physical address and, if an IOMMU is on, a map. Do not claim a DMA bug you did not fix.

Masterclass for PCI enumeration only: `09-filesystems-and-virtual-devices/sections/day-005-pci-enumeration-and-bars.md`.

## 9:50–10:40 am — P-states and C-states

A P-state is a performance request while the core is in C0. A C-state is idle. Deeper C-states save power and cost more to wake. A higher P-state request does nothing useful if the core is asleep.

ACPI `_CPC` publishes desired, minimum, maximum, energy-performance preference, and a feedback counter. `amd-pstate` writes desired, through shared memory or an MSR. The MSR path is the low-latency one. `acpi-cpufreq` is the older table driver. `schedutil` computes utilization on a wake or a tick and calls the driver. `performance` asks for the max. Userspace can cap it through sysfs (`scaling_max_freq`, the governor). The value you read back is the feedback counter or aperf/mperf.

Hardware-controlled means the CPU picks the frequency from your request and its own limits. You do not write a PLL register.

Intel: `intel_pstate` active mode, `IA32_HWP_REQUEST` holds minimum, maximum, desired, and EPP. You have not shipped that. The shape is the same.

Why a write would change nothing: wrong `_CPC` field, write on the wrong CPU, or the core in a deep C-state.

## 10:40–10:55 am — break

## 10:55–11:55 am — your driver, five minutes then the interruptions

Say: platform, tree, `schedutil` to the CPPC register, what you changed, how you knew the frequency moved, one failure. Concurrency: a governor update and a sysfs write can meet. The update runs on that CPU. A mutex is legal in that process context. A spinlock is what you use if a timer or interrupt touches the same state.

Write the real files in the margin. Empty margin means you look them up before Tuesday, and you do not invent them in the mock.

Interruptions to survive: What is a P-state? What is a C-state? What does the driver write? What does the CPU decide? What did you change? What is HWP?

## 11:55 am–12:35 pm — the platform list, one real line or a clean “I integrated this”

- PCIe: config space identifies the device, a BAR is the window, link training sets width and speed, AER is the error report, `lspci -vv` shows it.
- IOMMU: DMA translation. A failure is a fault on a device address that is not mapped.
- EDAC / MCE: corrected ECC is logged. Uncorrected can be fatal. EDAC decodes toward a DIMM. EINJ / ENPIJ injects. Name an injection only if you ran it.
- Perf / IBS: a counter is a total. IBS can give an IP.
- resctrl / PQoS: cache or bandwidth per cgroup. Intel calls it RDT (CAT, CMT, MBA).
- MSR and CPUID: CPUID tells you the feature. The MSR is the register. A wrong MSR is a general-protection fault.

## 12:35–1:15 pm — BMC and firmware

OpenBMC: you read the host console and the BMC log for a boot that never reached Linux. The last line separates a firmware hang from a kernel hang. Redfish is the HTTP API. IPMI is the older command set. SEL is the system event log. UEFI is the firmware that hands off to the bootloader. BIOS is the older name. EDK2 is the codebase. Your SNP bug was an EDK2 layout mismatch, not a BIOS menu setting.

## 1:15–2:30 pm — lunch

Away from the screen.

## 2:30–3:20 pm — C: performance-state table

A struct per state: frequency, performance level. An array per CPU. A function pointer for “apply this state” so you practice one. Reject a bad CPU id and a level the table does not have. Print the active state. No hardware.

## 3:20–4:00 pm — C: bounded buffer

`c/02-bounded-buffer.c`: one mutex, `not_full` and `not_empty`, and a `while` around each wait. Tuesday’s mock does not give you this one, so this is the only time you write it before the interview. It must print `ok`.

## 4:00–4:15 pm — break

## 4:15–5:15 pm — the Intel side, with his tools

Know what each tool reads. You do not claim Intel hardware work.

- `turbostat`: per CPU, `Avg_MHz` (APERF over the interval), `Busy%` (MPERF over TSC), `Bzy_MHz` (TSC MHz times APERF/MPERF, the speed while not idle), C-state residency columns, and package watts from RAPL. This is how you show a P-state request moved the clock.
- `scaling_cur_freq` is not proof. Depending on the driver it can be a request or a sampled estimate. APERF/MPERF or the CPPC feedback counter is the measurement.
- `cpupower frequency-info`, `idle-info`, and `monitor`: driver, governor, limits, idle states, live counters.
- `x86_energy_perf_policy`: reads and sets EPB and the HWP EPP field.
- `intel_pstate` active mode with HWP: the driver writes `IA32_HWP_REQUEST` (minimum, maximum, desired, EPP) and the hardware picks the frequency. Passive mode registers as `intel_cpufreq` under a normal governor such as `schedutil`. `amd-pstate` has the same split: `active` (EPP), `passive`, and `guided`.
- `intel_idle`: a C-state table per CPU model, entered with `MWAIT` and a hint. The cpuidle governor (`menu` or `teo`) picks the state from predicted idle time against each state’s exit latency and target residency. Residency counters are MSRs such as `MSR_CORE_C6_RESIDENCY` and `MSR_PKG_C6_RESIDENCY`. Perf exposes them as `cstate_core` and `cstate_pkg` events. His Panther Lake patch added that model to `arch/x86/events/intel/cstate.c`.
- RAPL: energy counters per domain (package, cores, DRAM, platform) and power limits PL1 and PL2, under `/sys/class/powercap/intel-rapl:*` (`energy_uj`). A request can be clipped by a power or thermal limit. That is a third reason a P-state write seems to do nothing.
- Uncore frequency: the ring or mesh clock, with its own min and max in sysfs.

Interruptions to survive: How did you know the frequency moved? Why can `scaling_cur_freq` mislead? EPP versus EPB? Why did a request not take effect? Which counter tells you a core reached C6?

## 5:15–5:55 pm — C practice, HackerRank style

`c/hr/d5-reach-time.c`: Dijkstra, the O(V^2) array version. Keep the smallest of duplicate links, and allow `w = 0`, so 0 cannot mean “no link.” A chain of 1999 links at 10^7 overflows `int`.

## 7:00–7:40 pm — intro, then the P-state story

Notes closed.

## 7:40–8:40 pm — upstream code walk, P-state

In `~/Documents/linux` (`origin/master`): `sugov_update_single_perf()` in `kernel/sched/cpufreq_schedutil.c` calls the driver’s fast path, `amd_pstate_adjust_perf()` in `drivers/cpufreq/amd-pstate.c`, then `amd_pstate_update()`, which writes through `msr_update_perf()` or `shmem_update_perf()`. The shared-memory path ends in `cppc_set_perf()` in `drivers/acpi/cppc_acpi.c`. Then the Intel shape: `intel_pstate_hwp_set()` and `intel_cpufreq_hwp_update()` in `drivers/cpufreq/intel_pstate.c`. Then find the same path in the distro tree you worked on.

## 8:40–10:00 pm — catch-up, then revision of Days 4 and 5

Redo anything vague from today first. Then both SNP stories and the P-state story, notes closed.

---

# Day 6 — Monday 7 December — memory, C, and the small gaps

Goal: four-level and five-level paging, then the C you can still be asked to write. Networking and the job-description extras stay inside their time boxes.

## Office gap 1, 60 min — virtual memory

A virtual address is translated through page tables rooted at CR3. A VMA says the process is allowed to use the range. A PTE names the frame. The TLB caches the translation. Demand paging: a VMA can exist with an empty PTE until the first touch.

Four-level, 4K pages: 48-bit canonical virtual addresses. Bits 63:48 copy bit 47. Indexes of 9 bits: PGD, PUD, PMD, PTE, then a 12-bit offset.

Five-level is on your resume. `CR4.LA57` adds PML5. Addresses become 57 bits. Bits 63:57 copy bit 56. It is chosen at boot. Software that assumes the 47-bit hole breaks.

Page fault: CPU faults, CR2 has the address, the error code says not-present versus protection, user versus kernel, write versus execute. No VMA, or a write that is not copy-on-write, is `SIGSEGV`. Anonymous first touch allocates and zeroes. File-backed fault uses the page cache. Copy-on-write, including after `fork`, copies the page and points the writer’s PTE at the copy. Then that TLB entry is invalidated and the instruction retries.

Minor fault: the page was already in memory. Major fault: it had to be read from backing storage.

Buddy allocator: physical pages in power-of-two blocks. Slab: caches of same-sized objects on top of the buddy allocator. `kmalloc` comes from there.

IOMMU, one sentence, already said on Saturday.

Masterclass: `13-virtual-memory-faults-and-reclaim/sections/day-001-address-spaces-vmas-page-tables-and-tlb.md` and `day-002-page-faults-demand-paging-and-zero-fill.md`.

Page-replacement algorithms: LRU is the idea. Linux uses a two-list approximation and reclaim. Do not derive the optimal algorithm.

## Office gap 2, 30 min — concurrency you might still be asked

Memory barrier: stores become visible to other CPUs in the order you require. `volatile` does not do this. An atomic or a lock does the ordinary case. `spin_lock_irqsave` is the interrupt-safe lock. A reader-writer lock allows concurrent readers. RCU, one sentence: readers do not take a lock, the writer waits a grace period before freeing. Per-CPU data avoids the lock when each CPU has its own counter. Lock order prevents deadlock.

You do not need the RCU implementation.

Masterclass: `16-kernel-synchronization-memory-ordering-and-rcu/sections/day-002-atomics-memory-ordering-and-barriers.md` and the first part of day 1 on choosing a primitive.

## Office gap 3, 30 min — C practice, HackerRank style

`c/hr/d6-page-walk.c`: tonight’s four-level and five-level walk, as code. Use `uint64_t` and unsigned shifts. A kernel address like `0xffff888000001abc` is canonical. Bits 63..47 copy bit 47 (4-level), or bits 63..56 copy bit 56 (5-level).

## 7:00–7:45 pm — C rules you can be asked to write

Pointer to pointer. `void *` for a byte walk, then cast to `unsigned char *` before you increment. Pointer to an array versus array of pointers. Undefined behavior: signed overflow, use after free, strict aliasing, unsequenced modification. `memcpy` for non-overlapping copies. `memmove` if the ranges overlap. Always check `malloc`. Shallow copy copies the pointer. Deep copy allocates a new object.

`03-c-toolchain-and-startup/sections/day-004-qualifiers-atomics-and-undefined-behavior.md`.

## 7:45–8:25 pm — networking, the IBM scope

TCP is a reliable byte stream. UDP is datagrams. The handshake is SYN, SYN-ACK, ACK. Close is FIN in each direction. DNS is a name lookup, usually UDP 53, then TCP to the address. HTTP is the application text. HTTPS is HTTP over TLS. ARP maps an IPv4 address to a MAC on the local link. A route is the next hop. On a host you use `ip addr`, `ip route`, `ss`, `ping`, and `dig` or `getent`. One real IBM incident if you remember it: symptom, what you checked, cause. If you do not remember one, say you helped the networking team with connectivity and do not invent a packet trace.

## 8:25–9:10 pm — job-description extras, then stop

Only if the posting lists them. Otherwise skip this block and add the time to the page-fault redraw.

- Android: apps above a runtime, HAL as the vendor boundary, Binder as the IPC. ART is the runtime. Dalvik was the old one. JIT compiles at run time. AOT compiles before. You have not worked on Android.
- Compiler: preprocessor, compiler, assembler, linker. Static linking copies the library into the binary. Dynamic linking loads it at start. GCC and Clang are front ends. LLVM is Clang’s backend infrastructure. You can read a command line. You do not claim compiler work.
- Container versus VM: namespaces and cgroups isolate a process on the host kernel. A VM has its own kernel, which is what KVM runs. You know the difference from KVM. You do not need Docker internals.

## 9:10–10:00 pm — C: request queue

Singly linked list: insert, delete, search, display, reverse in place, free, empty-queue behavior. No recursion on reverse. `-Wall -Wextra`. This is the interview list question. `c/01-list.c` already has tests if you want them.

Redraw the four-level walk once before you stop.

---

# Day 7 — Tuesday 8 December — mock

Goal: interruption. No new subsystem. Do not open a debugging-tool list or an Android page.

## Office gap 1, 40 min — intro and resume, the real lines only

Two minutes, not a speech. February 2024, trees 5.10–6.8, SNP, P-state, IBM as production Linux, the promotion to senior in March 2026 as more of the same platform work if that is true. Most challenging issue: the launch bug. Most useful contribution: the one you can walk to a file. If you cannot walk to a file, pick the bug whose evidence you can still describe.

Resume lines you must answer: kernel versions and distros, OLK-6.6 SNP, guest_memfd, GHCB, RMP, the EDK2 launch bug, P-state, OpenBMC, perf/IBS, EDAC, resctrl, five-level paging, TSA as a speculative-buffer flush you carried, LKP / Avocado / ELVES as the validation you ran.

## Office gap 2, 50 min — three stories, timed (a meeting room, a walk, or the commute)

P-state, five minutes. SNP port, five minutes. Launch bug, three minutes. One OpenBMC boot, two minutes. Notes closed. Write down only the sentence that went vague.

## 7:00–8:15 pm — technical mock

Ten questions, not eighty. Two or three sentences, then a follow-up.

1. Process versus thread, and what a context switch saves.
2. Walk `read` from the instruction to the copy.
3. Spinlock versus mutex, including the hard-IRQ case.
4. Walk a page fault, then say what LA57 changes.
5. `kmalloc` versus `vmalloc`, and `GFP_ATOMIC`.
6. What you changed on the P-state path.
7. RMP, `guest_memfd`, and why the host cannot read private memory.
8. The launch bug: how you knew it was firmware.
9. You requested a higher P-state. Prove the core ran faster, then give three reasons it might not.
10. Find the bug: `clk = of_clk_get(np, 0); if (!PTR_ERR_OR_ZERO(clk)) rate = clk_get_rate(clk);`

## 8:15–8:30 pm — break

## 8:30–9:30 pm — C mock

One problem, 45 minutes, no hints: `c/hr/d7-lru-faults.c`, unopened until now. `./run.sh d7` is the judge. Scanning every frame on each touch times out at `f = 10^5`. Then 15 minutes: explain every line. If it passes and you cannot explain a line, that is the failure. If time is left, write the bounded buffer from Sunday again from memory.

## 9:30–10:00 pm — repair one miss, then one question for them

Re-speak the single answer that was vague. Prepare one question for him that is about the team’s kernel work, not about leave or tools. For example: how new-platform power support, such as the Panther Lake and Nova Lake enablement upstream, moves from the upstream tree into the product kernels the team ships.

---

# Day 8 — Thursday 10 December — diagnostic

## How to use the replan

First half: theory and closed-notes recall. Second half: practical work, starting with one independent C function. Evening: spoken answers, project walkthroughs, or a mock. Use office gaps as they come; don't assume seven study hours.

The four daily DSA problems (two easy, two medium) are a practice pool, not a quota. Start with one easy function; try a medium when you can implement, test, and explain the easy one independently. Old `d1`–`d7` redos are optional. No catch-up debt. Each drill provides `main`, input handling, a signature, constraints, and tests. You write the logic and debug first. On request: one hint at a time; no unsolicited review or generated solution unless you explicitly ask.

Teaching format: hands-on whiteboard mentoring. Start with a concrete puzzle and let you predict, then reveal the trap and give the plain-language definition. Try it on your VM with expected output; for kernel topics trace the relevant code in `~/Documents/linux` (`origin/master`). Use short asides where useful, a one-line **Moral**, and a **Your turn** exercise you implement yourself. Teach one concept at a time.

### Active plan — 14–17 December

Earlier days are reference only. Use Days 12–15 below: two days for C and the customer driver requirement, then two days for resume-based Intel prep. First half is theory, second half is practical work, and evening is spoken recall or a mock. Prioritize what you can demonstrate independently; this is a focused pass, not mastery of every topic.

### Common interview problems — swap into the daily C slot

Start with a puzzle: is `00100` a palindrome as a string? What about its numeric value `100`? Same word, different representation and input contract. Trace the variants first; implement one, not all four in a sitting.

- **Thu — strings and arrays:** exact-match string palindrome (empty, one character, mixed case); integer-array palindrome (empty, negatives, duplicates). Other picks: reverse a string in place, find a character's frequency, move zeros to the end while preserving order.
- **Fri — integers and lists:** decimal integer palindrome (no string conversion; negatives are false; test zero, trailing zeros, and near `INT_MAX`). Other picks: reverse a singly linked list or find its middle.
- **Sat — list, stack, queue:** palindrome over singly linked-list values (restore the list if you mutate it); balanced brackets; circular queue wraparound. Empty and single-node lists count as palindromes.
- **Sun/Mon — search and sorted data:** binary search for the first occurrence; merge two sorted arrays; find a pair with a target sum in a sorted array. Use the existing sorting practice first.

Each selected drill comes with `main`, a function signature, sample input/output, and edge tests. You write the logic. For C recall, explain what changes across string, integer, array, and list palindrome inputs before choosing how to implement one.

Efficiency is part of every drill. Define the input size (characters, digits, elements, or nodes), state worst-case time and auxiliary space, and justify both by counting passes, buffers, and recursion frames. Mention early exits separately from the worst case. For palindrome drills, target O(n) time and O(1) extra space for strings and arrays, O(d) time and O(1) extra space without overflow for an integer with d digits, and O(n) time for lists. For lists, compare a buffer or stack with an in-place approach that restores the input. During sorting recall, compare sorting best, average, and worst cases, auxiliary space, and stability; state any assumptions behind the bounds.

## First half — C recall

Arrays, bounds, function parameters, and how to represent “no result” separately from an integer value. Explain each without notes before checking.

## Second half — one independent C function

Second-largest distinct element: use the provided `main` and implement only `second_largest`. No sorting; aim for O(n) time and O(1) extra space. Test duplicate maxima, negatives, and no-result inputs. Record time, what passed, and whether you needed a hint. Optional next pick: `p10e1`; `d1` is not the starting task.

## Evening — short diagnostic

Do five 60-second spoken answers: process, `copy_process`, thread versus process, thread to CPU, and spinlock versus mutex. Log what you couldn't explain and use it to pick weekend repairs. The longer mock is optional today.

---

# Day 9 — Friday 11 December — his domain

## Second half — optional DSA picks (choose one)

`p11e1` rotate (k up to 10^18), `p11e2` backspace. Choose from the easy and medium picks below in the same practical block.

## 2:30–4:00 pm — Intel power

HWP and the `IA32_HWP_REQUEST` fields (min, max, desired, EPP), EPP, `intel_pstate` active versus passive mode, `intel_idle`, C-state residency, RAPL. Source of truth: `drivers/cpufreq/intel_pstate.c`, `drivers/idle/intel_idle.c`, `drivers/powercap/intel_rapl_common.c`.

## 4:00–5:00 pm — his tools, hands-on

`turbostat`, `cpupower frequency-info` and `idle-info`, `x86_energy_perf_policy`. Read every column you show. If one is not available on the VM, say why: no MSR access in the guest.

## 5:00–5:35 pm — optional `d3` redo (swap for the daily C pick)

## 7:00–7:45 pm — P-state story

Spoken, timed at three minutes, recorded. Problem, what you integrated, how you measured it, and what changed.

## 7:45–9:00 pm — upstream walk

`schedutil` → `amd-pstate` → CPPC, then the Intel HWP path for the same decision. One sentence on where each one writes the hardware.

## Second half — optional DSA picks (choose one)

`p11m1` next greater element (monotonic stack), `p11m2` window maximum (deque).

---

# Day 10 — Saturday 12 December — repair 1

## 9:00–10:30 am — weakest topic 1

From Thursday's ranking. Read, close, explain, reopen, fix.

## 10:30 am–12:00 pm — weakest topic 2

## 12:00–12:35 pm — optional `d4` redo (swap for the daily C pick)

## 2:30–4:30 pm — debugging, hands-on

Start with a puzzle: an oops names a function and an offset. Is that where the bug started, or just where it became visible? On the VM, capture the first report with `dmesg`, distinguish oops from panic, and map a frame to source with `scripts/faddr2line` or `scripts/decode_stacktrace.sh` using matching build symbols. Then read one KASAN report: access, allocation stack, and free stack. Explain the evidence before proposing a fix.

## 4:30–5:05 pm — optional `d5` redo (swap for the daily C pick)

## Second half — optional DSA picks (choose one)

`p12e1` merge sorted, `p12e2` list dedupe, `p12m1` reverse in k-groups, `p12m2` minimum rooms (interval sweep).

## 7:00–8:00 pm — both SNP stories

Timed, three minutes each.

## 8:00–9:15 pm — weakest topic 3

## 9:15–10:00 pm — revision, notes closed

---

# Day 11 — Sunday 13 December — repair 2 and mock 2

## 9:00–10:30 am — memory

Page walk, the page fault path, `kmalloc` versus `vmalloc`, GFP flags, and which contexts may sleep.

## 10:30–11:05 am — optional `d6` redo (swap for the daily C pick)

## 11:30 am — CPUFreq module lab: build, inject, debug

Build a read-only module that accepts a CPU number, acquires its policy with `cpufreq_cpu_get()`, logs the related CPU mask and min/max limits, and releases it with `cpufreq_cpu_put()`. The learner writes the logic. Compare a clean snapshot with `related_cpus` and the `scaling_{min,max}_freq` sysfs attributes.

Then inject a controlled logic bug: the parameter is correct, but the lookup receives the wrong CPU. Test with two CPUs in different policies, or with a requested CPU that should have no policy. Use `dmesg` to capture the symptom and dynamic debug (`pr_debug`) to show the requested CPU and the actual lookup argument. If ftrace is available, trace `cpufreq_cpu_get()` to confirm the call path; a function trace alone does not establish its arguments. Fix the bug and rerun the same cases. A VM without any CPUFreq policies can still show the argument mismatch but cannot validate a successful snapshot.

## 2:30–4:30 pm — weakest topics 4 and 5

## 4:30–5:05 pm — optional `d7` redo (swap for the daily C pick)

## Second half — optional DSA picks (choose one)

`p13e1` count of x (lower and upper bound), `p13e2` integer square root, `p13m1` top-k, `p13m2` ship capacity (binary search on the answer).

## 7:00–8:00 pm — mock 2

Sixty minutes: forty technical, twenty live C.

## 8:30–10:00 pm — repair the two worst answers

---

# Day 12 — Monday 14 December — C and driver baseline

## First half — C foundations

Arrays versus pointer parameters, strings and bounds, structs, pointer lifetime, and allocation/free. Trace list insertion/deletion, stack push/pop, and queue enqueue/dequeue. Predict first, then verify.

## Second half — customer requirement, first working build

Customer: “Given a Linux CPU number, report its CPUFreq policy's related CPUs and min/max limits in kHz. Never change policy or hardware state. Report invalid CPUs and missing policies clearly.” Check for CPUFreq sysfs policies and headers matching the running kernel. Learn module init/exit, build/load/unload, kernel logs, and policy reference ownership. You write the entire module and build file; coaching is process and API questions only. Compare a working snapshot to sysfs where available; otherwise verify the no-policy path and record the coverage gap.

## Evening — one independent C function

Pick palindrome or a list operation. Use provided boilerplate and tests for this separate C drill. Explain edge cases, worst-case time, and auxiliary space.

---

# Day 13 — Tuesday 15 December — C and driver debugging

## First half — DSA and driver fundamentals

Trace bubble, selection, insertion, merge, quick, and heap sort. Compare best/average/worst time, space, and stability; know when counting/radix apply. Review stack/queue boundaries and list ownership. Distinguish module init/exit from device probe/remove; contrast a diagnostic module with a bound driver, and know where file operations fit in a character device.

## Second half — customer bug ticket

“The snapshot doesn't match the requested CPU.” Once your baseline works, choose and introduce the fault yourself. Create a test that distinguishes correct and incorrect behavior, inspect `dmesg`, use dynamic debug for values and ftrace if useful for call flow, fix it, and rerun the same test. If CPUFreq is absent, demonstrate the mismatch with logged arguments and leave successful policy validation explicitly unverified.

## Evening — closed-notes check

Write one sort helper, stack/queue operation, or list mutation from a signature. Run edge tests and justify complexity. Summarize the driver bug as symptom → evidence → fix → retest. Don't carry unfinished implementation into resume days.

---

# Day 14 — Wednesday 16 December — resume: power and platform work

## First half — power story and fundamentals

Explain your AMD P-state/CPUFreq/CPPC integration: what you changed, what Linux requested, what the hardware selected, and what you measured. Contrast Intel HWP/EPP and C-state residency without claiming Intel implementation experience.

## Second half — evidence walkthrough

Pick one real patch or integration path. Walk it from entry point to hardware-facing step; name files you can verify, a failure case, and the actual validation. Use upstream `~/Documents/linux` (`origin/master`) for mechanisms; don't confuse upstream with your downstream changes.

## Evening — resume mock

Two-minute intro, three-minute power story, and follow-ups on ownership, backports, testing, and regressions. Log one weak answer.

---

# Day 15 — Thursday 17 December — resume: SNP, debugging, final mock

## First half — SEV-SNP and launch failure

Trace one actual change and your QEMU/KVM/EDK2 launch failure: symptom → hypothesis → evidence → fix → validation. Separate your contribution from team work. Review process/context switch, page faults, and locking only where they support your answers.

## Second half — resume-based mock

Rehearse the intro, P-state, SNP, and one platform/backport example. Include one debugging follow-up: what evidence would you collect first, and why? Repair the weakest answer from Wednesday and test it with a different follow-up.

## Evening — final card only

Capture verified facts, measurements, and two questions for Intel. No new material or unfinished lab work.

## Friday 18 December — interview day

If the slot is in the morning, do not study that morning.

Otherwise: three hours before, redraw the page fault and the context switch. Two hours before, P-state and the SNP launch. Ninety minutes before, the intro once. One hour before, stop. One card: the firmware fact, the P-state file or function if you have it, and the three `turbostat` columns (`Avg_MHz`, `Busy%`, `Bzy_MHz`).


---

# Stories

## SNP on openEuler 6.6

Upstream split confidential memory into shared and private. Private pages live in `guest_memfd`. KVM memory attributes mark a guest physical range. On AMD, private updates the RMP. The GHCB is the shared `VMGEXIT` page. OLK-6.6 already had live migration and Hygon CSV. You brought the upstream path across and kept those working.

## Launch failure

Launch ioctls succeeded. RMP entries were present. The guest’s first fetches did not match the OVMF map of the CPUID page, the secrets page, and the measured regions. The fix aligned that layout. Attestation confirmed it.

## P-state

`schedutil` chooses a target. `amd-pstate` writes the CPPC desired register from `_CPC`. The processor picks the frequency. You read the feedback counter or aperf/mperf. Intel’s corresponding register is `IA32_HWP_REQUEST`. You integrated this on EPYC distro trees. You did not design CPPC.
