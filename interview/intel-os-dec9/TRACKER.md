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

- **Interview moved:** Friday 18 December 2026 (decided 9 Dec, 9:54 pm). Hours unchanged.
- **State on 9 Dec:** learner reports Days 1–7 all studied, plus extra (debugging, virtualization, SNP, P-state/C-state and his tools, virtual memory, synchronization part 3, `d2`–`d7`). Not yet proven: treat every topic as `taught` until it survives a mock.
- **This week's job:** no new material. Prove it out loud under time, log every vague answer, repair it, and keep C sharp with timed redos from a blank file.
- **Next:** Monday 14 Dec — resume array bounds and function parameters; write one palindrome function and log time, tests, and complexity. IBM cancelled; Intel Friday is the only target.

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

## Replan — interview Friday 18 December

Common C drills are [swap-in practice](intel-os-dec9.md#common-interview-problems--swap-into-the-daily-c-slot), not extra homework. For Intel, trace palindrome variants for strings, integers, arrays, and linked lists; implement one independently. For each drill, record the input size, worst-case time, auxiliary space, and what drives both bounds.

First half: theory and closed-notes recall. Second half: practice; start with one independent C function. Evening: spoken answers, project work, or mock. See the [replan and teaching format](intel-os-dec9.md#how-to-use-the-replan). Four daily DSA problems are optional picks, not a quota. Generate tests with `python3 tools/make_hr_daily.py` from the repo root. Older C redos are optional swaps; no carryover backlog.

### Thu 10 Dec — diagnostic

| Block | Status | Evidence / note |
|---|---|---|
| First half — C recall: arrays, bounds, function parameters, no-result handling | todo | |
| Second half — second-largest distinct element, function only | todo | Time, tests passed, hints used |
| Optional DSA picks — `p10e1` `p10e2` `p10m1` `p10m2` | optional | `c/hr/DAILY.md` |
| Evening — five spoken answers: process, `copy_process`, thread vs process, thread to CPU, spinlock vs mutex | todo | Log gaps for weekend repair |

### Fri 11 Dec — half day, his domain

| Block | Status | Evidence / note |
|---|---|---|
| Optional DSA picks — `p11e1` `p11e2` `p11m1` `p11m2` (rotate, backspace, monotonic stack, deque window); easy 20 min, medium 35 min | optional | `c/hr/DAILY.md` |
| 2:30 pm — Intel power: HWP (`IA32_HWP_REQUEST`), EPP, `intel_pstate` active vs passive, `intel_idle`, C-state residency, RAPL | todo | upstream `drivers/cpufreq/intel_pstate.c`, `drivers/idle/intel_idle.c` |
| 4:00 pm — his tools hands-on: `turbostat`, `cpupower`, `x86_energy_perf_policy`; read every column you show | todo | |
| 5:00 pm — `d3` from blank | todo | |
| 7:00 pm — P-state story spoken, timed 3 min, recorded | todo | |
| 7:45 pm — upstream walk: schedutil → amd-pstate → CPPC, then the Intel HWP path | todo | |
| 9:00 pm — repair the worst answer of the day | todo | |

### Sat 12 Dec — full day, repair 1

| Block | Status | Evidence / note |
|---|---|---|
| Optional DSA picks — `p12e1` `p12e2` `p12m1` `p12m2` (merge, list dedupe, reverse k-group, interval sweep); easy 20 min, medium 35 min | optional | `c/hr/DAILY.md` |
| 9:00 am — weakest topic 1 (from Thursday ranking) | todo | |
| 10:30 am — weakest topic 2 | todo | |
| 12:00 pm — `d4` from blank | todo | |
| 2:30 pm — kernel debugging lab: capture first oops, map a frame to source, interpret a KASAN report | todo | Decoded file:line; access, allocation, and free stacks; evidence before fix |
| 4:30 pm — `d5` from blank | todo | |
| 7:00 pm — both SNP stories, timed 3 min each | todo | |
| 8:00 pm — weakest topic 3 | todo | |
| 9:15 pm — revision, notes closed | todo | |

### Sun 13 Dec — full day, repair 2 and mock 2

| Block | Status | Evidence / note |
|---|---|---|
| Optional DSA picks — `p13e1` `p13e2` `p13m1` `p13m2` (lower/upper bound, isqrt, top-k, binary search on answer); easy 20 min, medium 35 min | optional | `c/hr/DAILY.md` |
| 9:00 am — memory: page walk, page fault path, `kmalloc`/`vmalloc`/GFP, contexts | todo | |
| 10:30 am — `d6` from blank | todo | |
| 11:30 am — CPUFreq module lab: build a clean snapshot, inject a wrong-CPU lookup, debug and retest | todo | Record baseline, reproduction, requested vs actual lookup argument, and same tests after fix |
| 2:30 pm — weakest topics 4 and 5 | todo | |
| 4:30 pm — `d7` from blank | todo | |
| 7:00 pm — mock 2: 60 min, 40 technical + 20 live C | todo | |
| 8:30 pm — repair the two worst answers | todo | |

### Mon 14 Dec — his commits

| Block | Status | Evidence / note |
|---|---|---|
| Optional DSA picks — `p14e1` `p14e2` `p14m1` `p14m2` (degrees, spiral, topo sort + min-heap, grid BFS); easy 20 min, medium 35 min | optional | `c/hr/DAILY.md` |
| Office gap 1 — pick 5 of his upstream commits; for each: problem, fix, how you would test it | todo | |
| Office gap 2 — two HackerRank redos, the ones that failed or ran over time | todo | |
| Office gap 3 — resume defence: every line, "how did you prove it?" | todo | |
| 7:00 pm — turbostat or cpupower source: one code path end to end | todo | |
| 8:15 pm — three questions to ask him, written | todo | |
| Evening — [core C and DSA checkpoint](intel-os-dec9.md#monday-14-december-checkpoint--core-c-and-dsa-recall) for Intel | todo | Closed-notes traces and sort comparisons; one function plus edge cases |

### Tue 15 Dec — Intel rehearsal

| Block | Status | Evidence / note |
|---|---|---|
| First half — CPUFreq, AMD CPPC vs Intel HWP, C-state residency, debugging story | todo | Policy vs measurement; evidence and validation |
| Second half — one independent C drill from Monday’s weakest area | todo | Edge tests, time and auxiliary space |
| Evening — short Intel mock | todo | One gap to redo Wednesday and retest Thursday |

### Wed 16 Dec — last repairs

| Block | Status | Evidence / note |
|---|---|---|
| Optional DSA picks — `p16e1` `p16e2` `p16m1` `p16m2` (parent-array height, bit reverse, DSU, trie); easy 20 min, medium 35 min | optional | `c/hr/DAILY.md` |
| Office gaps — the three stories once more, timed; one fresh C problem | todo | |
| 7:00 pm — repair anything still vague; final revision card | todo | |
| 9:30 pm — stop | todo | |

### Thu 17 Dec — light

| Block | Status | Evidence / note |
|---|---|---|
| Optional DSA picks — `p17e1` `p17e2` `p17m1` `p17m2` (anagram, Boyer-Moore, 0/1 knapsack, LIS n log n); easy 20 min, medium 35 min | optional | `c/hr/DAILY.md` |
| Evening — revision card only, 45 min; no new material; sleep by 10:30 | todo | |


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
- 9 Dec: Interview moved to Friday 18 December. Learner reports Days 1–7 studied; the remaining 8 days are proof (mocks, timed C from blank) and repair, not new material.
- 5 Dec, evening: P-state and SEV-SNP stay on Monday, when the EPYC servers are available. Saturday night and Sunday cover Friday's debugging day and Saturday's non-SNP work. Paging moves from Monday to Tuesday morning.

## Default teaching tone

Kaiwan Billimoria style, strict: `.cursor/rules/kaiwan-teaching-tone.mdc`.
