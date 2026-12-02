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

- **Day:** 1 — Wednesday 2 December — OS fundamentals
- **Now:** Theory first. At 7:50 pm the learner moved every remaining Day 1 coding task to the end of the night.
- **Pointer quiz (live MCQ, 10 questions):** 10/10. Covered `**` types, writing through `*pp`, pass-by-value pointers, dangling aliases, freeing 2D allocations, the `realloc` leak, `n*n` overflow, linked-list delete via `**pp`, `int[3][4]` versus `int **`, and the `CLONE_VM` shared `mm` with refcount.
- **5:44 pm:** office over. Task 1 (`fork`) is done. Task 2 and `d1` were not started.
- **Next:** fork / exec / wait / zombie / context switch, then scheduling, synchronization, and IPC. Coding last: `clone(CLONE_VM)`, `d1-min-time.c`, and one FCFS or round-robin scheduler. Notes-closed revision, including the deferred syscall checks, sits between the theory and the coding.

Status words: `todo`, `taught` (material covered, no explain-back yet), `done` (explained back or tests pass), `vague` (redo in a catch-up block).

## Day 1 — Wed 2 Dec

| Block | Status | Evidence / note |
|---|---|---|
| Office gap 1 — OS architecture | done | 2 Dec: lesson re-delivered. Model answer for the three entries and `buf` given. Extra covered: boot chain (UEFI → NVRAM boot entries → shim → GRUB → kernel → PID 1), Secure Boot versus measured boot, MOK and lockdown, `ExitBootServices` and what survives, BSP (bootstrap processor, INIT-SIPI-SIPI, SNP `AP_CREATE`; also board support package), ACPI tables (RSDP, MADT, MCFG, DSDT, `_CPC`) kept live by the kernel, the e820 memory map, DRAM training before the kernel. The learner’s own boot explanation was right in direction; it needed precision on firmware versus bootloader and on what is handed over. Also covered: a `read()` trace to virtio-blk (`trace/`), how binary hardware grew into an OS, and why memory stores software while the CPU actively fetches, decodes, executes, and transforms state. Short explain-back and hardware-control checks move to tonight's revision. |
| Office gap 2 — process and thread | taught | Pointer prerequisite done (quiz 10/10). Clone flags table covered (`mm`, `files`, `fs`, `sighand`, `signal`, `cred`: share+refcount vs copy). Learner wrote `c/03-clone-sharing.c` Task 1 (`fork`: parent sees counter 0 → `mm` copied, COW). Also covered: what `mm_struct` is, process in RAM vs CPU, PID allocation (`alloc_pid`), kernel built by a compiler, ELF binaries, `bzImage`. Task 2 coding moved to the end of the night. |
| 7:50 pm — fork, exec, wait, zombie, context switch | todo | Theory. Started after the reorder. |
| 8:15 pm — scheduling, names only | todo | |
| 8:35 pm — synchronization | todo | |
| 8:55 pm — IPC | todo | |
| 9:15 pm — notes-closed revision | todo | Include the deferred syscall and hardware-control checks. |
| End — coding | todo | `clone(CLONE_VM)` Task 2, then `d1-min-time.c` (`./run.sh d1`, 7 tests), then one FCFS or round-robin scheduler. |

## Day 2 — Thu 3 Dec

| Block | Status | Evidence / note |
|---|---|---|
| Office gap 1 — C memory model, `c/00-pointers.c` without `[]` | todo | |
| Office gap 2 — file descriptors and one syscall | todo | |
| Office gap 3 — `d2-distinct-window.c` | todo | |
| 7:00 pm — kernel tree and modules | todo | |
| 7:40 pm — kernel memory and context | todo | |
| 8:30 pm — character driver map | todo | |
| 8:50 pm — C: command processor | todo | |
| 9:40 pm — revision | todo | |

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
