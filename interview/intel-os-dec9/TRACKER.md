# Intel OS interview — progress tracker

Read this first on any device, then the day’s section of `intel-os-dec9.md`.
Update it at the end of every session and push, so the next device starts
from what was actually done, not from the calendar.

Branch: `interview/intel-os-dec9` on `jdssh` (github.com:jeevandeepJD/system_programming_masterclass).

```sh
git fetch jdssh && git switch interview/intel-os-dec9 && git pull
# after a session
git add interview/intel-os-dec9/TRACKER.md && git commit -m "Tracker: <day> <block>" && git push
```

PDFs after editing the plan: `python3 tools/render_interview_pdfs.py`.

## Resume point

- **Day:** recovery — Saturday 5 December evening and Sunday 6 December, on jd-sever. Friday and Saturday daytime were missed (office server outage).
- **Now:** Kernel memory and context, then P-state. SNP is Sunday morning.
- **Done already:** Day 1 architecture, fork/exec/zombie/context switch, scheduling names, sync parts 1–2, C memory in depth, `d1` 7/7.
- **Left closed until Monday:** virtual memory and five-level paging. Tuesday stays the mock.
- **Next:** one sitting on `kmalloc` / context, then CPPC and the P-state story. Sunday: SNP, the launch bug, a short oops path, then say both stories.

- **8:05 pm Day 2:** home late. Evening trimmed: `d1` 8:15, kernel memory and context 9:00, revision 9:35. Kernel tree/modules and char-driver map move to Day 3 evening. Day 3 and Saturday daytime did not happen.

Status words: `todo`, `taught` (material covered, no explain-back yet), `done` (explained back or tests pass), `vague` (redo in a catch-up block).

## Day 1 — Wed 2 Dec

| Block | Status | Evidence / note |
|---|---|---|
| Office gap 1 — OS architecture | done | 2 Dec: lesson re-delivered. Model answer for the three entries and `buf` given. Extra covered: boot chain (UEFI → NVRAM boot entries → shim → GRUB → kernel → PID 1), Secure Boot versus measured boot, MOK and lockdown, `ExitBootServices` and what survives, BSP (bootstrap processor, INIT-SIPI-SIPI, SNP `AP_CREATE`; also board support package), ACPI tables (RSDP, MADT, MCFG, DSDT, `_CPC`) kept live by the kernel, the e820 memory map, DRAM training before the kernel. The learner’s own boot explanation was right in direction; it needed precision on firmware versus bootloader and on what is handed over. Also covered: a `read()` trace to virtio-blk (`trace/`), how binary hardware grew into an OS, and why memory stores software while the CPU actively fetches, decodes, executes, and transforms state. Short explain-back and hardware-control checks move to tonight's revision. |
| Office gap 2 — process and thread | taught | Pointer prerequisite done (quiz 10/10). Clone flags table covered (`mm`, `files`, `fs`, `sighand`, `signal`, `cred`: share+refcount vs copy). Learner wrote `c/03-clone-sharing.c` Task 1 (`fork`: parent sees counter 0 → `mm` copied, COW). Also covered: what `mm_struct` is, process in RAM vs CPU, PID allocation (`alloc_pid`), kernel built by a compiler, ELF binaries, `bzImage`. Task 2 coding moved to the end of the night. |
| 7:50 pm — fork, exec, wait, zombie, context switch | taught | Covered at 7:53 pm. Explain-back skipped; learner moved to scheduling. |
| 8:15 pm — scheduling, names only | taught | Names and one flaw each. No formulas. Linux is preemptive; the policy to name is a fair run queue, not SJF. |
| 8:35 pm — synchronization | moved | Slept at 10 pm, tired after office. Moved to Day 2 office gap 1. |
| 8:55 pm — IPC | moved | Day 2 office gap 2. |
| 9:15 pm — notes-closed revision | moved | Day 2 9:40 pm revision. | Include the deferred syscall and hardware-control checks. |
| End — coding | moved | `d1` to Day 2 7:00 pm; `04-fork-exec.c` to Day 2 office gap 3. | `clone(CLONE_VM)` Task 2, then `d1-min-time.c` (`./run.sh d1`, 7 tests), then one FCFS or round-robin scheduler. |

## Day 2 — Thu 3 Dec

Replanned at 10:17 am: Day 1 evening not done (slept). `00-pointers.c` dropped (quiz covered it); command processor replaced by `04-fork-exec.c`; `d2` moves to the Saturday catch-up.

| Block | Status | Evidence / note |
|---|---|---|
| Office gap 1 — synchronization (from Day 1) | taught | Kaiwan module 09 parts 1–2 (critical section, `i++` race, 4 sources of concurrency, deadlock/lock order, spinlock vs mutex, IRQ self-deadlock, `irqsave`). Notes: `notes/day-02-synchronization.pdf`. Pending: `race.c`, quiz answers, Part 3 (atomics, refcount, per-CPU, RCU). |
| Office gap 2 — IPC (from Day 1), then file descriptors and one syscall | partial | IPC not done. Instead (learner-driven): C memory in depth (`notes/c-memory-in-depth.pdf`), stack/heap structure, why kmalloc over arrays, C→ELF→execve→VMAs, compiler vs libc vs syscalls, interactive traces (`notes/c-program-to-hardware.html`, `notes/how-stack-and-heap-are-created.html`, verified heap/stack 132 KB on VM), what a process is (`task_struct`/`mm_struct` fields), when created (`copy_process`), all creation doors, process vs thread, path to the CPU (run queue, EEVDF, context switch). Scheduler quiz: Q1 close (said 4, answer 3), Q2 right, Q3 blank (CR3/TLB). |
| Office gap 3 — `c/04-fork-exec.c` (15 min) | todo | Not started; move to Saturday catch-up with `d2`. |
| 7:00 pm — `d1-min-time.c` (from Day 1) | done | 7/7 at 9:05 pm. Learner built the binary-search-on-answer logic (check function inside the search); final code written with the agent after compile-level mistakes (name mismatch, shadowed `t`, `jobs` not reset per guess). Learned: array size is lost through a pointer (pass `n`), `hi = min_t * m` in `long long`, early `break` to avoid sum overflow. Redo from blank on Saturday without help. |
| 7:45 pm — kernel tree and modules | todo | |
| 8:20 pm — kernel memory and context | todo | |
| 9:00 pm — character driver map | todo | |
| 9:20 pm — revision, notes closed | todo | include Day 1 checks |
| Saturday catch-up — `d2-distinct-window.c` | todo | |

## Day 3 — Fri 4 Dec (half day)

| Block | Status | Evidence / note |
|---|---|---|
| 2:30 pm — logs, oops, panic | todo | |
| 3:20 pm — tools | todo | |
| 4:15 pm — `d3-bad-regions.c` | todo | |
| 7:00 pm — how you debug, error paths | todo | |
| 8:00 pm — two resume bugs, spoken | todo | |
| 8:50 pm — C: 2D error matrix | todo | |
| 9:40 pm — revision | todo | |

## Day 4 — Sat 5 Dec

| Block | Status | Evidence / note |
|---|---|---|
| 9:00 am — virtualization shape | todo | |
| 9:40 am — addresses and IOMMU | todo | |
| 10:20 am — SEV, SEV-ES, SNP | todo | |
| 11:35 am — launch failure | todo | |
| 12:20 pm — C: block states | todo | |
| 2:30 pm — `d4-merge-ranges.c` | todo | |
| 3:15 pm — fill the empty brackets | todo | Record the real files, fields, and firmware fact below |
| 4:30 pm — upstream code walk, SNP launch | todo | |
| 7:00 pm — both SNP stories | todo | |
| 8:00 pm — catch-up | todo | |
| 9:00 pm — revision, Days 1–3 | todo | |

## Day 5 — Sun 6 Dec

| Block | Status | Evidence / note |
|---|---|---|
| 9:00 am — device model | todo | |
| 9:50 am — P-states and C-states | todo | |
| 10:55 am — your driver | todo | Record the real files below |
| 11:55 am — platform list | todo | |
| 12:35 pm — BMC and firmware | todo | |
| 2:30 pm — C: performance-state table | todo | |
| 3:20 pm — `c/02-bounded-buffer.c` | todo | must print `ok` |
| 4:15 pm — the Intel side, his tools | todo | |
| 5:15 pm — `d5-reach-time.c` | todo | |
| 7:00 pm — intro, P-state story | todo | |
| 7:40 pm — upstream code walk, P-state | todo | |
| 8:40 pm — catch-up, revision Days 4–5 | todo | |

## Day 6 — Mon 7 Dec

| Block | Status | Evidence / note |
|---|---|---|
| Office gap 1 — virtual memory | todo | |
| Office gap 2 — concurrency | todo | |
| Office gap 3 — `d6-page-walk.c` | todo | |
| 7:00 pm — C rules | todo | |
| 7:45 pm — networking | todo | |
| 8:25 pm — JD extras | todo | |
| 9:10 pm — C: request queue, `c/01-list.c` | todo | |

## Day 7 — Tue 8 Dec

| Block | Status | Evidence / note |
|---|---|---|
| Office gap 1 — intro and resume | todo | |
| Office gap 2 — three stories, timed | todo | |
| 7:00 pm — technical mock, 10 questions | todo | |
| 8:30 pm — C mock, `d7-lru-faults.c` | todo | first open on Tuesday |
| 9:30 pm — repair one miss, question for him | todo | |

## Facts to fill from your own work

Fill these from commits and notes, never from memory alone. An empty line stays empty in the interview.

- SNP on OLK-6.6, files and fields touched:
- Launch bug, firmware region / address / GUID, and what the guest fetched:
- P-state, distro tree, files or functions touched, and how the frequency change was measured:
- One leak or regression found in validation:

## Vague answers to redo

(Add one line per answer that went vague, with the day. Clear it when re-spoken cleanly.)

## Decisions so far

- 2 Dec: The source of truth is this branch’s plan, not the earlier ChatGPT plan. Its facts section overrides generic answers.
- 2 Dec: Hours are office 10–6 on weekdays (study in gaps), 7–10 pm every day, Friday afternoon free, weekends full, early mornings optional.
- 2 Dec: Two C programs a day. One is the day’s task. The other is a HackerRank-style problem in `c/hr/`, judged by `run.sh` (PASS / WRONG / TLE / CRASH), in the format of the Cisco test.
- 2 Dec: The interviewer is most likely Kaushlendra Kumar (Intel power and performance). P-state and his tools are the priority. Error-path bugs are on Day 3.
- 2 Dec: Learn from basics first, using upstream Linux (`~/Documents/linux`, `origin/master`) as the reference, then go into the code.
- 2 Dec: No unrequested reviews of the resume.
- 5 Dec: Office server outage ate Friday and Saturday daytime. Recovery is on jd-sever. Saturday night is kernel context plus P-state (Kumar is power and performance). Sunday is SNP, the launch bug, and a compressed oops path. Monday remains paging. Tuesday remains the mock. Coding catch-up (`04-fork-exec.c`, `d2`, `clone`, `d4`) only if those stories are spoken.

## Default teaching tone

Kaiwan Billimoria style, strict: `.cursor/rules/kaiwan-teaching-tone.mdc`.
