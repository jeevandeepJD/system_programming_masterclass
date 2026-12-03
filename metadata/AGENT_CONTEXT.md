# Systems Engineering Masterclass — Agent Context

## Purpose

This file is the persistent operating framework for any AI agent continuing
the Systems Engineering Masterclass.

It is **not model training code** and does not modify an AI model's weights.
It is a durable context and decision log that should be read at the beginning
of each masterclass session.

Use it together with:

1. `metadata/COURSE_ROADMAP.md` — approved fundamentals-first strategy,
   confidence gates, required skill lanes, specialization policy, and
   upstream outcome.
2. `metadata/curriculum-tracker.docx` — authoritative
   curriculum order, objectives, exercises, and mastery checkpoints.
3. `metadata/MASTERCLASS.md` — detailed historical handoff and learning
   record.
4. This file — current operating rules, preferences, suggestions, and updates.

## Required agent workflow

Before creating or continuing a lesson:

1. Read this file.
2. Read `metadata/COURSE_ROADMAP.md` and preserve its foundation gates.
3. Read the current checkpoint in `metadata/MASTERCLASS.md`.
4. Consult the relevant week in the authoritative `.docx` tracker.
5. Inspect existing weekly lessons and challenges to avoid repetition.
6. Read `metadata/WEEKLY_PROGRESS.md` for prepared modules/evidence.
7. Continue from demonstrated understanding, not merely from the calendar.

After every user suggestion, correction, preference, or planning update:

1. Apply it to the work immediately when appropriate.
2. Append a short entry to the **Decision and Update Log** below.
3. Update the consolidated rules in this file if the change affects future
   sessions.
4. Update `metadata/MASTERCLASS.md` only when learning progress or the broader
   curriculum checkpoint meaningfully changes.

Do not claim that a preference is saved unless the relevant Markdown file was
actually updated.

## Personal GitHub backup

The active masterclass checkout is a git repo with remote `jdssh`:

`git@github.com:jeevandeepJD/system_programming_masterclass.git`

After a **major milestone** (completed week, mastery checkpoint, or similarly
durable learning snapshot), commit the relevant masterclass files if needed
and push to `jdssh` for personal reference:

```bash
git push jdssh master
```

Do not push every small lesson edit. Do not push secrets, private keys, or
unrelated home-directory files.

## Curriculum authority

- The `.docx` tracker is the source of truth for sequence and scope.
- The course restarted from the first curriculum topic.
- Tracker week labels define curriculum order only; they are not deadlines or
  assumptions about how many calendar days the learner studies.
- Earlier out-of-order work remains useful historical evidence but does not
  automatically complete tracker weeks.
- A week advances through understanding and evidence, not elapsed time.
- User-entered confidence, hours, status, and mastery remain the user's honest
  self-assessment; do not invent or auto-fill them.

## Weekly module workflow

For each curriculum week/module:

1. Create coherent lesson sections under the current numbered topic folder's
   `sections/` directory.
2. Render the consolidated PDF at the topic-folder root as
   `week-NN-material.pdf`.
3. Open the PDF in the editor.
4. When useful, create reinforcement under that topic's `challenges/`
   directory.
5. Choose the activity format based on the concept:
   - interactive HTML simulation,
   - quiz,
   - coding or debugging problem,
   - terminal experiment,
   - tracing or diagram exercise,
   - prediction-and-observation challenge.
6. Interactive material is optional. Do not force HTML when another format
   teaches the concept better.
7. Prefer the loop:
   **predict → run/observe → explain → connect to the larger system**.
8. Do not reveal challenge solutions before the learner attempts them unless
   requested.
9. A week is a mastery module, not a seven-day deadline. Preserve the exact
   stopping point when the learner needs more time.

## Teaching and writing style

**Default tone (strict):** `.cursor/rules/kaiwan-teaching-tone.mdc` — Kaiwan
Billimoria's hands-on mentor style. It overrides anything below that conflicts.

- Teach from first principles: WHY before HOW.
- Write like a knowledgeable systems mentor at a whiteboard.
- Keep notes natural, conversational, varied, and easy to read.
- Do not make lessons monotonic, bland, or mechanically templated.
- Begin with a motivating question or concrete problem.
- Introduce terminology only after establishing why the idea is needed.
- Mix short passages, diagrams, examples, predictions, and deeper technical
  explanations.
- Use plain language without sacrificing correctness.
- Connect concepts across layers:
  physics → logic → CPU → machine code → C → OS → kernel → hardware.
- Connect to Linux, kernel, QEMU/KVM, and virtualization experience where it
  genuinely clarifies the topic.
- Compare x86-64, AArch64, and RISC-V at real architecture boundaries:
  ISA/ABI, exception entry and privilege, paging/TLB behavior, memory
  ordering and atomics, alignment/endianness, ELF/toolchain conventions,
  context switching, virtualization, and IOMMU behavior.
- Do not force the same comparison into every lesson. State whether each
  difference belongs to the ISA, ABI, microarchitecture, platform, compiler,
  kernel policy, or runtime configuration. Use POWER, s390, LoongArch, or
  32-bit variants only when they expose an otherwise hidden assumption.
- Use `references/ARCHITECTURE_COMPARISON.md` as the reusable comparison map,
  then verify detailed claims against current architecture manuals, ABI
  specifications, and Linux architecture code.
- Encourage “Where does that actually exist?” and similar questions.
- Distinguish specification, encoding, physical implementation, runtime
  state, and software policy.
- Enthusiasm should come from discovery, not artificial praise or excessive
  punctuation.
- Minimize chat and tool-token usage now that the workflow is established:
  keep status/final messages brief, avoid rereading known context, search only
  the relevant scope, batch independent checks, and do not regenerate or
  explain unchanged material. Do not reduce lesson quality or skip required
  validation merely to save tokens.
- Prefer the organized offline library, existing repository references,
  installed manuals, local source trees, and reproducible VM experiments.
  Use internet research only when local material is outdated, incomplete, or
  insufficient for a version-sensitive claim; quality and correctness take
  priority over staying offline.
- The learner has an electronics background but wants dormant knowledge
  reactivated. Use short recall cues, first-principles reconstruction,
  circuit/timing diagrams, and simulation evidence where electronics explains
  a CPU, memory, bus, or device mechanism. Do not assume either complete
  recall or complete unfamiliarity, and do not create a detached electronics
  or ASIC syllabus.

## Mastery framework

For major concepts, gather evidence across four dimensions:

1. **Explain** — explain it from first principles without notes.
2. **Draw** — draw the complete path or relationship.
3. **Observe** — demonstrate it on Linux, hardware, or a simulator.
4. **Build** — implement or simulate a simplified version.

Use exercises to expose gaps rather than merely generate a score.

## Current checkpoint

- Stage 1 — Foundations of Computation
- Topic — Electricity, States, Bits, and Information
- Active branch: `master`
- Current module: Week 1 — From Physical State to CPU Control
- Active confidence gate: Gate A — CPU, C, assembly, and toolchain clarity
- Week 1 contains seven daily sections in one consolidated PDF.
- Weekly modules are the approved official format.
- Specialization pivots, proof-of-fit sprints, active upstream issue
  selection, and ToyOS expansion are planned but deferred until their
  foundation gates.
- Weeks 2–16 and their supporting projects are prepared but inactive.
  Preparation does not advance the Week 1 resume point, prove learner
  understanding, or complete any confidence gate.

## Prepared repository state

“Prepared” below means that learner-facing source material and a consolidated
PDF exist. It does **not** mean that the learner has studied, attempted,
explained, drawn, observed, built, or mastered the material.

### Prepared weekly modules

1. `01-foundations-to-cpu/` — physical state, representation, Boolean logic,
   arithmetic/state circuits, a minimal CPU, ISA/machine code, control flow,
   privilege, exceptions, and system calls. A visual pass added fifteen SVG
   diagrams without replacing the lesson text.
2. `02-assembly-memory-and-c/` — x86-64 and RISC-V assembly, ABI reasoning,
   memory hierarchy, cache/layout/NUMA foundations, and the C execution model.
3. `03-c-toolchain-and-startup/` — pointers and lifetime through preprocessing,
   compilation, linking, ELF loading, and process startup.
4. `04-cpu-and-chip-design/` — the transistor/CMOS and timing depth needed for
   systems work, with bounded RTL and synthesis observation.
5. `05-riscv-cpu-microarchitecture/` — datapath/control, a runnable RV32I
   subset, pipelining and hazards, caches, TLB/MMU, and a C-to-hardware trace.
6. `06-toyos-bootstrap-and-exceptions/` — freestanding kernel startup,
   Multiboot2/GRUB2, serial output, descriptor tables, exceptions, QEMU, and
   GDB.
7. `07-memory-processes-and-scheduling/` — ToyOS frame allocation, paging,
   heap ownership, ring-0 tasks, context switching, timer handling, and
   bounded scheduling.
8. `08-user-mode-syscalls-and-ipc/` — one ring-3 process, per-process page
   tables, embedded ELF loading, checked user copies, educational `int 0x80`,
   descriptors, and a bounded pipe.
9. `09-filesystems-and-virtual-devices/` — tiny ramfs/VFS plus PCI discovery,
   BAR mapping, and checked QEMU EDU MMIO. IRQ operation, DMA, a real block
   layer, page cache, and journaling remain explicitly unimplemented.
10. `10-linux-processes-and-signals/` — process identity and lifetime,
    `fork`/`exec`/`wait`, job-control structure, signals, `/proc`, `strace`,
    and GDB.
11. `11-threads-and-concurrency/` — pthread lifetime and ownership, races,
    mutexes, condition variables, queues, C11 atomics, memory ordering,
    deadlock, false sharing, and debugging.
12. `12-linux-io-and-readiness/` — descriptors and open-file state, short and
    interrupted I/O, nonblocking operation, page-cache visibility and
    durability boundaries, pipes/backpressure, readiness APIs, `mmap`, and
    bounded debugging evidence.
13. `13-virtual-memory-faults-and-reclaim/` — VMAs, page tables and the TLB,
    demand paging and zero-fill, `mmap`/`mprotect`/COW, allocator lifetime,
    zones, the buddy allocator, NUMA, reclaim, writeback, swap, OOM selection,
    and VM observation. It contains fifteen SVG diagrams and a bounded
    `projects/linux-vm/` lab; it does not induce host reclaim or OOM.
14. `14-kernel-entry-contexts-and-interrupts/` — kernel-tree navigation,
    syscall and exception entry/return, page-fault entry, hardware IRQs,
    descriptors and handlers, softirqs, threaded IRQs, workqueues,
    preemption/atomic-context/sleepability rules, and tracing discipline. It
    contains fifteen SVG diagrams and the read-only
    `projects/linux-kernel-contexts/` lab. Scheduler selection is deliberately
    deferred.
15. `15-linux-scheduler-evolution/` — the scheduling problem and task-state
    loop, wait/wakeup and `try_to_wake_up`, per-CPU runqueues, selection and
    context switching, evolution from Linux 0.12 through O(1) and CFS to
    Linux 6.12 EEVDF, scheduler classes and guarantees, SMP placement,
    topology/NUMA/cgroup/KVM relationships, and an evidence-led debugging
    report. It contains fifteen SVG diagrams and the bounded
    `projects/linux-scheduler/` lab.
16. `16-kernel-synchronization-memory-ordering-and-rcu/` — execution-context
    and primitive selection, compiler/CPU memory ordering, spinlocks,
    mutexes and priority inheritance, refcounts, seqcounts, per-CPU state,
    RCU publication/grace periods/reclamation, and evidence-led debugging
    with lockdep, KCSAN, and RCU-stall boundaries. It contains fifteen SVG
    diagrams and the bounded `projects/linux-kernel-sync/` lab.

### Prepared implementation and lab continuity

- `projects/toyos/` is one continuous kernel with preserved milestone
  profiles for Weeks 6–9; do not fork it per lesson.
- `projects/linux-system-programming/` supports Weeks 10–11.
- `projects/linux-io/` supports Week 12.
- `projects/linux-vm/` supports Week 13 with host-safe observations and
  simulators for buddy/NUMA and reclaim/OOM policy.
- `projects/linux-kernel-contexts/` supports Week 14 with userspace
  observations and read-only checks against the pinned kernel source.
- `projects/linux-scheduler/` supports Week 15 with a teaching runqueue
  simulator, bounded wakeup/context-switch/affinity/inversion observations,
  a self-only report, and read-only pinned-source checks. It does not request
  real-time policy, edit cgroups, mount tracefs, offline CPUs, or induce
  sustained host pressure.
- `projects/linux-kernel-sync/` supports Week 16 with bounded C11/POSIX
  analogs for primitive selection, acquire/release publication, spinlocks,
  sleeping locks/PI support, refcounts/seqcounts/per-thread state, and an
  epoch-based RCU teaching simulator. It does not prove a Linux kernel path,
  request RT policy, load modules, or enable privileged tracing.
- The modern teaching source is local Linux 6.12, tag `v6.12`, commit
  `adc218676eef25575469234709c2d87185ca223a`. Linux 5.10 is no longer the
  primary modern reference.
- Kernel mechanism lessons use the order:
  **required syntax → Linux 0.12 → why it evolved → ToyOS boundary →
  Linux 6.12/current behavior → bounded observation**.
- The Linux 0.12 source is the first small implementation used to expose the
  whole mechanism. Linux 6.12 is the implementation reference for modern
  claims. Runtime output proves only what the lab actually observes.

## Explicit pending work

1. **Learner progress remains at Week 1.** No prepared week may be marked
   complete until the learner provides Explain/Draw/Observe/Build evidence.
   Gates A, B, and C remain open.
2. **Weeks 15–16 are prepared, not mastered.** Their deterministic wrappers and
   source checks are authoring validation only. Learner predictions,
   Explain/Draw/Observe/Build answers, optional traces, controlled
   measurements, and final debugging reports remain unattempted.
3. **The dedicated visual retrofit is complete for Weeks 1–16.** Each module
   now has one overview roadmap and two topic-specific diagrams per day.
   Future visual edits should correct a concrete teaching or rendering gap;
   do not regenerate accepted prose or add decorative duplication.
4. **Post-synchronization kernel depth remains pending:** modules and drivers,
   device model/sysfs, DMA/IOMMU, storage/block/VFS
   depth, networking, eBPF/perf tracing, KVM/virtio/SEV-SNP, namespaces,
   cgroups, and the contribution pathway defined in
   `metadata/COURSE_ROADMAP.md`.
5. **No mastery, specialization, upstream contribution, or interview-readiness
   claim has been earned merely by generating these files.** Preserve the
   distinction between repository preparation and learner evidence.

## Decision and Update Log

### 2026-09-15 — Curriculum authority

The user selected `metadata/curriculum-tracker.docx`
as the authoritative 66-week plan and asked to restart from the beginning.

### 2026-09-16 — Daily lesson format

The user requested one daily lesson PDF displayed in the editor, followed by
hands-on reinforcement when useful. Challenges may be HTML, quizzes, coding,
terminal work, or another suitable format; interactivity is optional.

### 2026-09-16 — Writing tone

The user requested natural, engaging, easy-to-understand notes rather than
monotonic or bland textbook prose.

### 2026-12-03 — Kaiwan tone as the default

The user liked a synchronization lesson written in Kaiwan Billimoria's style
(puzzle first, "try it" on the VM, `<< asides >>`, **Moral:**, "your turn")
and asked to make it the strict default for all masterclass teaching. See
`.cursor/rules/kaiwan-teaching-tone.mdc`.

### 2026-09-16 — Personal GitHub backup

The user linked the masterclass repository to
`git@github.com:jeevandeepJD/system_programming_masterclass.git` (remote
`jdssh`) and asked to push after major milestones for personal reference.

### 2026-09-16 — Persistent update framework

The user requested a Markdown context/framework file that records every
suggestion and update. This file was created as the append-only operational
decision log. Future agents must update it after each such instruction.

### 2026-09-16 — Git repository linked

The user reported that the `masterclass` folder is now linked to their Git
repository. Treat lesson sources, challenges, tracker artifacts, context
files, and supporting scripts as version-controlled work. Do not create
commits, push changes, rewrite history, or modify remotes unless the user
explicitly asks.

### 2026-09-16 — Daily Git publication workflow

The user requested that all relevant daily generated material be pushed:
lesson Markdown, rendered PDFs, optional challenges, exercises, scripts, and
context updates. Before publishing each daily batch, show or determine the
pending changes and let the user choose whether they should become a separate
commit or be incorporated into the current HEAD. Never assume an amend,
squash, merge, or history rewrite. For the current update, the user selected
a **separate commit**.

### 2026-09-16 — Local source-material library

The user provided a ZIP and standalone learning materials in `~/Downloads`
and asked for curriculum-relevant items to be selected, renamed, and
organized in the masterclass folder.

- Local library: `references/library/`
- Trackable catalog: `references/README.md`
- The imported library is Git-ignored by default because it contains
  third-party books and code; do not push it without explicit user direction.
- Use these resources selectively for lessons. Cite exact chapter/page
  ranges instead of assigning whole books.
- Kernel/driver books may contain outdated APIs; verify examples against the
  current kernel documentation and source.
- The archive's nested Git metadata, swap files, executables, object files,
  shared libraries, and crash dumps were excluded.

### 2026-09-17 — Use source materials while preparing notes

The user explicitly approved referring to the organized source-material
library when preparing lessons. For each lesson:

- begin with the authoritative tracker objective, not a book's chapter order;
- consult the most relevant local book or lab collection;
- synthesize explanations in the masterclass's natural mentor tone rather
  than copying source text;
- cite the book and exact chapter/page range when a lesson materially relies
  on it;
- cross-check time-sensitive Linux/kernel details against current official
  documentation or source;
- continue using experiments and observed behavior as evidence rather than
  treating a book as unquestionable authority.

### 2026-09-17 — Source materials are flexible, not strict

The local books and labs are optional references, not curriculum constraints.
If they are outdated, incomplete, unclear, or conflict with current practice,
use up-to-date internet sources instead. Prefer primary sources such as:

- current Linux kernel documentation and source,
- current architecture/vendor manuals,
- standards, RFCs, and official project documentation,
- maintained upstream repositories and release notes.

Clearly distinguish stable foundational concepts from version-specific
details. Include source links and the relevant version/date in daily notes
when freshness matters. Do not browse merely to replace timeless
first-principles explanations; browse when recency or verification adds real
value.

### 2026-09-17 — Daily resume tracker and repository README

The user requested a daily tracker so study can resume exactly where it
stopped. `DAILY_PROGRESS.md` is now the concise source of truth for the
current daily position, pending evidence, questions, and next action. Update
it after every completed or interrupted study session. The root `README.md`
provides the repository entry point and directs readers to that tracker.

### 2026-09-17 — Day 2 continuity and Day 3 generation

The user requested Day 2 be regenerated with explicit continuity from Day 1,
and requested Day 3. Day 2 now retrieves Day 1's voltage-to-bit model before
introducing encoding and meaning. Day 3 is a mastery workshop rather than an
automatic jump to the next topic, because progression depends on evidence.

### 2026-09-17 — Sequence-only daily progression

The user may skip calendar days and requested that daily study artifacts use
only a continuous day count. Daily lessons, PDFs, and challenges now use
`day-NNN-*` names with no dates or week numbers. The launcher opens the
highest available day by default and accepts `MC_DAY=N` for an earlier day.
The curriculum tracker still controls topic order, but its week labels are
not a schedule. Progress displays should show **Day N + current topic**, not a
date or study-week number.

### 2026-09-17 — Seven-lesson preview

The user asked to see notes covering a full week-like span. Since daily
artifacts are sequence-based, Days 4–7 were prepared to complete a seven-day
preview together with existing Days 1–3. Prepared future lessons must not
move the learner's resume point automatically. `DAILY_PROGRESS.md` should
separate **current resume point** from **prepared next lessons**.

### 2026-09-17 — Historical problem-solving path to the modern CPU

The user wants more than descriptions of modern components. Lessons must
reconstruct the questions, constraints, and reasoning that led from early
calculation to modern computers:

- why humans wanted calculation to be mechanized;
- how counting tools, mechanical calculators, punched media, Boolean algebra,
  telegraphy, relays, vacuum tubes, transistors, and integrated circuits each
  solved a limitation of the previous approach;
- how arithmetic circuits emerge from switches and logic;
- why storage, a clock, control, and conditional behavior are needed;
- why stored programs and instruction sets exist;
- how a CPU performs simple calculations through datapath and control;
- how machine instructions, assembly, compilers, operating systems, and
  applications build on that machinery.

Every lesson should state the point of the current topic and connect it to the
end-to-end path. Historical material should explain engineering motivation,
not become a detached list of names and dates. Where historical attribution
is nuanced, avoid simplistic “one person invented the computer” stories.

Also preserve an important precision: a conventional computer does not
literally “think.” It executes physical state transitions according to
circuits and encoded instructions. Higher-level reasoning and AI emerge from
software, algorithms, learned parameters, and enormous compositions of those
simple operations.

### 2026-09-17 — Accelerated pacing for early foundations

The user finds the early daily units too small and wants roughly three of the
original narrow lessons combined into one study day so the course reaches
advanced systems material sooner. Increase early-day density while preserving
the causal chain and hands-on evidence. Do not simply concatenate three PDFs:
remove repetition, merge retrieval/mastery sections, and target a coherent
approximately three-hour concept-plus-lab unit. Acceleration may reduce
calendar time, but must not skip prerequisites or mark mastery without
evidence.

The user asked to preserve the existing natural tone, historical reasoning,
and detailed explanations. Rather than replacing the accepted material
directly, the accelerated version is being developed on
`experiment/accelerated-foundations` for comparison. The chosen experiment
maps original Days 1–3 into accelerated Day 1, original Days 4–7 into
accelerated Day 2, and begins Boolean logic on accelerated Day 3. Merge only
after explicit approval.

### 2026-09-22 — Additional Linux learning materials

The active checkout is currently `/home/jd/Desktop/masterclass`; scripts and
documentation should resolve paths relative to the repository instead of
assuming `~/masterclass`.

The user added seven files for source review. SHA-256 verification showed
that the CS:APP, OSTEP, and TLPI PDFs were exact duplicates of existing local
library copies, so those root-level duplicates were removed. Four unique and
relevant EPUBs were renamed and added to the ignored local library:

- *Hands-On System Programming with Linux* (Kaiwan Billimoria, 2018)
- *Linux Kernel Programming*, 2nd ed. (Kaiwan Billimoria, 2024)
- *Linux Kernel Programming Part 2: Character Device Drivers and Kernel
  Synchronization* (Kaiwan Billimoria, 2021)
- *Linux Kernel Debugging* (Kaiwan Billimoria, 2022)

Use the 2024 second edition as the strongest local kernel-programming
companion, while still checking current upstream documentation/source. Use
the Part 2 and Debugging books as targeted references for drivers,
interrupts, synchronization, tracing, sanitizers, Oops/panic, KGDB, and
kdump/crash. The source catalog contains the detailed curriculum mapping and
age caveats.

### 2026-09-22 — EPUB-to-PDF conversion

At the user's request, the four newly added EPUBs were converted to
searchable A4 PDFs with page numbers using Calibre 9.13.0. The original EPUBs
remain beside the PDFs. Calibre must be run with `PYTHONNOUSERSITE=1` on this
VM because a user-installed `lxml` version otherwise conflicts with Fedora's
`html5-parser`/system `libxml2`. Prefer the PDF paths in lesson citations so
page references remain stable.

### 2026-09-23 — Instructor-led Linux/kernel training set

The user added 18 PDFs from an earlier training course plus the authoritative
curriculum DOCX. The DOCX now lives at the repository root. The PDFs were
renamed and organized under `references/library/training/kaiwantech/`:

- seven 2024 kernel-internals modules (01–04, 06, 08, 09);
- a four-part, mostly 2015-era memory-management series;
- cgroup slides and cgroup v2 notes;
- programmer checklist and kdump/crash notes;
- Makefile and Git references;
- Jonathan Corbet's OSS Europe 2023 kernel report.

Preserve the missing module numbers 05 and 07. Prefer the 2024 modules where
they overlap older material. Treat the memory-management series as
conceptual/legacy and verify all implementation details against current
kernel source. Treat the 2023 kernel report as a historical snapshot. The
source catalog contains exact curriculum mappings and freshness warnings.

### 2026-09-23 — Continue both pacing branches

The user needs more time to choose a pacing model and asked that lessons
continue on both branches. Keep their curriculum scope aligned so comparison
is fair:

- `master`: Days 8–10 split Boolean logic and logic gates into three
  90–120-minute lessons.
- `experiment/accelerated-foundations`: accelerated Day 3 covers the same
  Boolean-logic checkpoint in one approximately three-hour unit.

Do not merge either pacing model based only on file generation. Wait for the
learner's explicit preference after reviewing or attempting both.

### 2026-09-23 — Complete accelerated seven-day material set

At the user's request, the accelerated branch now contains Days 1–7:

1. physical state through representation and meaning;
2. signed numbers, bitwise reasoning, overflow, and ALU bridge;
3. Boolean logic and physical gates;
4. adders, mux/decoder/encoder, storage, clocking, and registers;
5. minimal CPU, tiny ISA, and fetch/decode/execute;
6. ISA/microarchitecture, instruction encoding, machine code, and
   x86-64/RISC-V comparison;
7. branches/loops, privilege, exceptions/interrupts, vectoring, system calls,
   and safe userspace observation.

Each is designed as an approximately three-hour concept-plus-lab unit.
Prepared material does not imply completion. Keep `master` and the
accelerated branch separate until the learner decides pacing explicitly.

### 2026-09-23 — Weekly modules replace daily lessons on experiment

The user prefers weekly organization over daily sequencing. The weekly
conversion was isolated on `experiment/weekly-modules`, preserving both
`master` and `experiment/accelerated-foundations`. This was the initial
weekly experiment; its original `weekly/` directory was later superseded by
the learner-first numbered topic folders recorded below.

“Week” means a mastery module, not a calendar deadline. The learner may take
more than seven days. Keep both daily branches unchanged while the weekly
structure is evaluated.

### 2026-09-23 — One PDF contains seven daily sections

The user clarified that “weekly” means one weekly PDF containing seven days'
worth of material—not relabeling each existing day as a separate week.
`experiment/weekly-modules` now groups the original accelerated Day 1–7
sources and labs into one weekly package. `tools/build_week.py` renders the
weekly overview plus all seven daily sections and merges them into one
topic-root `week-NN-material.pdf`. Keep daily source sections for
maintainability, but present one consolidated PDF to the learner.

### 2026-09-24 — Three complete weekly packages

After removing incomplete untracked Week 2–5 drafts from an interrupted
generation, the user requested three complete weeks. The weekly branch now
contains:

- Week 1: physical state through CPU control and privilege;
- Week 2: x86-64/RISC-V assembly, ABI, memory hierarchy/cache, layout/NUMA,
  and the C abstract machine;
- Week 3: pointers/lifetime/aggregates/atomics through compilation, linking,
  ELF loading, and program startup.

Each week has one overview, seven maintainable daily source sections, labs,
and one consolidated PDF. Prepared Weeks 2–3 do not advance the learner's
resume point or imply mastery.

### 2026-09-24 — Clickable challenge links in weekly PDFs

The user requested challenge links inside the PDFs. `tools/build_week.py` now
appends each day's relevant challenge links immediately after that daily
lesson section. C, assembly, Python, and shell labs include copy-paste
commands using repository-relative paths. Every challenge link is relative
to the consolidated PDF's location (for example,
`../week-001/challenges/day-002-overflow-lab.c`), including directly
openable HTML labs. A GitHub source link is retained as a fallback. Do not
embed machine-specific `file://` or `localhost` URLs. `tools/build_week.py`
uses `pypdf` (`python3-pypdf` on Fedora) to preserve literal relative URIs
after PDF merging.

Rebuild a weekly PDF after adding or renaming a challenge so its generated
links remain accurate.

### 2026-09-24 — Interactive theory checks after major sections

The user requested simple interactive trivia/MCQs after major theory
sections. Every daily section in Weeks 1–3 now has a generated,
self-contained `day-NNN-theory-check.html` with four concept-specific MCQs.
Answers and explanations remain hidden until submission.

Quiz source data lives in each module's `quizzes.json`;
`tools/generate_quizzes.py` regenerates the HTML. Treat quiz scores as
diagnostic retrieval evidence, not mastery. Weekly PDF generation places each
quiz link after its matching daily lesson alongside practical labs.

### 2026-09-24 — Coding challenges where implementation adds evidence

The user requested coding challenges at appropriate points, not merely
theory quizzes. Audit every weekly package for concepts that become clearer
through implementation. Add focused starter code with TODOs and self-checks
when coding provides meaningful Build evidence; do not force code onto
historical or purely conceptual material.

Week 1 now adds coding labs for bit-pattern conversion/interpretation,
Boolean functions and NAND completeness, and a four-bit ripple-carry adder.
Existing CPU, ISA, exception, assembly, memory, C, and toolchain sections
already contain coding or terminal labs.

Challenge entries must never be a bare command. Each practical section should
state what the lab teaches, distinguish starter/TODO code from an observation
program, link the source file before the command, and tell the learner to
predict or implement before running it. Starter programs should also print a
short orientation when executed unchanged.

### 2026-09-24 — Deep CPU and chip-design mental model

The learner expects to move quickly through familiar foundations and wants a
deeper hardware path—not an indefinitely basic-only course. Add a sustained
chip/CPU-design track that explains:

- MOSFET and CMOS switching at the useful device/circuit level;
- transistor networks implementing restoring gates;
- delay, capacitance, fan-out, power, noise margin, and timing;
- combinational and sequential circuits, setup/hold, metastability, and
  clocking;
- RTL, HDL simulation, synthesis, netlists, and physical-design overview;
- ALU, register file, control, datapath, a simple CPU, then pipelining,
  hazards, caches, TLB/MMU, and memory interfaces;
- an end-to-end trace from a simple C task to instructions, control signals,
  gate transitions, and transistor-level charge/voltage changes.

Use SystemVerilog/Verilog, waveform simulation, Yosys/Verilator or Icarus, and
small ngspice experiments where useful. The goal is not professional analog
IC design; it is a physically grounded understanding of how software causes
computation. Keep the ToyOS/software track and CPU/chip track connected at the
ISA boundary.

The user approved this direction. After completing the three prepared review
modules, the next learner-facing package should be
`04-cpu-and-chip-design/`. The guided ToyOS track follows after enough CPU,
RTL, timing, and toolchain foundations are in place.

### 2026-09-30 — Hardware depth constrained to systems needs

The user explicitly rejected an HDL/chip-design detour. Weeks 4–5 are now
prepared with this boundary:

- Week 4 uses transistor/CMOS, timing, one minimal RTL lab, and one synthesis
  observation only to explain what physically exists beneath a CPU.
- Week 5 returns immediately to CPU datapath/control, a runnable RV32I
  subset, pipelining/hazards, cache/TLB/MMU, and an end-to-end C task trace.

Do not expand future material into analog design, fabrication, advanced HDL,
verification methodology, or physical-design specialization unless directly
required by a systems concept. The next major track after these foundations
is guided ToyOS.

The VM now has the supporting open-source tools installed:
ngspice 47, Icarus Verilog 13, Verilator 5.046, GTKWave 3.3, and Yosys 0.67.

### 2026-09-30 — Fundamentals-first roadmap and tracker synchronization

The user approved a fundamentals-first strategy. `metadata/COURSE_ROADMAP.md`
is the canonical repository roadmap and the DOCX tracker contains the same
strategy addendum. Active work remains on one foundation module at a time.

Three confidence gates control later pivots:

- Gate A: CPU/C/assembly/toolchain clarity
- Gate B: hardware/software boundary
- Gate C: operating-system mental model

Kernel debugging, CPU scheduling, cross-layer subsystem paths, interview
readiness, and C practice are continuous required lanes. Market-validation
sprints, specialization changes, active upstream issue selection, and ToyOS
expansion start only after their corresponding gates. Passive market
observation and upstream reading/testing may continue during foundations.

### 2026-09-24 — Learner-first topic folders

The user approved a topic-first root layout so finished materials are visible
before authoring machinery. Official topic folders are:

- `01-foundations-to-cpu/`
- `02-assembly-memory-and-c/`
- `03-c-toolchain-and-startup/`

Each contains `week-NN-material.pdf`, `overview.md`, `sections/`,
`challenges/`, and `quizzes.json`. Supporting content lives under
`references/`, `tools/`, `metadata/`, and `archive/`. Future topic packages
should follow the same numbered-root convention. Keep PDF challenge links
relative to the topic folder (`challenges/<file>`).

### 2026-09-24 — Weekly format promoted to master

The user approved the weekly format as the official course structure.
`experiment/weekly-modules` is promoted to `master`. Preserve earlier pacing
approaches as explicit backups:

- `backup/narrow-daily` — the former master branch;
- `backup/accelerated-daily` — the former accelerated-foundations branch.

Interactive theory checks use conversational labels such as “Now check your
understanding,” appear after the relevant lesson section, and keep practical
labs alongside them. Continue future work on `master` using weekly packages.

### 2026-09-30 — Cross-architecture comparison policy

The user requested differences among major architectures wherever they are
necessary, including updates to existing material. The primary comparison set
is x86-64, AArch64, and RISC-V. Add concise architecture lenses at genuine
boundaries rather than repeating a generic RISC-versus-CISC sidebar.

Every comparison must separate architecture from ABI, microarchitecture,
platform, toolchain, kernel policy, and runtime configuration. Existing Weeks
1–3 and 5 now include targeted comparisons, and
`references/ARCHITECTURE_COMPARISON.md` is the maintained reusable reference.
Future ToyOS and Linux/kernel lessons must compare entry state, page tables,
TLB maintenance, context switching, memory barriers, interrupts,
virtualization, and DMA/IOMMU mechanisms when those differences affect the
mental model or code.

### 2026-09-30 — Token-efficient operation

The user requested sharply reduced token usage because the course structure
and generation process are now established. Future sessions should use short
responses, targeted file reads/searches, batched work, and concise handoffs.
Preserve technical correctness, validation, persistent context updates, and
the depth of learner-facing lessons.

### 2026-09-30 — Offline-first source policy

The user requested that lesson generation rely on offline material as much as
possible without compromising quality. Start with the local reference library,
repository documentation, installed man pages/tool documentation, local Linux
source, and experiments. Consult current primary internet sources only to fill
gaps or verify time-sensitive details.

### 2026-10-01 — Reactivate prior electronics knowledge

The learner comes from an electronics background but reports that much of the
knowledge has faded. Electronics material should therefore function as
structured retrieval and reconnection: voltage/current/charge, MOSFET/CMOS,
delay/power, storage cells, clocking, buses, and physical data movement should
appear where they explain the path from transistors to CPUs and kernel-visible
hardware. Keep the depth bounded by systems-programming needs and connect each
circuit concept upward to architecture, C, Linux, drivers, or debugging.

### 2026-10-01 — Optional transistor-family curiosity primer

The learner requested slight coverage of transistor families beyond NMOS/PMOS
without expanding the core curriculum. Keep this material in the optional
`references/electronics/transistor-family-primer.pdf` and link it from Week 4
Day 1. The required CPU path remains centered on MOSFET/CMOS; the primer
provides bounded context on BJTs, JFETs, enhancement/depletion devices,
FinFETs, GAAFETs, and power-device relatives.

### 2026-10-05 — Continuous ToyOS Weeks 6–7 prepared

Weeks 6 and 7 are prepared as learner-facing packages:

- `06-toyos-bootstrap-and-exceptions/week-06-material.pdf`
- `07-memory-processes-and-scheduling/week-07-material.pdf`
- one continuous implementation under `projects/toyos/`

Do not copy or fork a kernel per week. `CONFIG_MILESTONE=6` preserves the
bootstrap/exception milestone and `CONFIG_MILESTONE=7` extends the same
sources with memory management and scheduling. Keep both profiles buildable
and testable so later work does not erase earlier evidence.

The offline boot contract is GRUB2 plus Multiboot2 under QEMU, not a
Limine-only workflow. The prepared host has GRUB2 tools 2.12, xorriso 1.5.8,
QEMU system x86 10.2.2, GDB 17.2, Clang/LLD 22.1.8, and OVMF installed.
Use the repository Makefile and packaged `grub.cfg`; keep commands and links
repository-relative. Limine may be evaluated later as an alternative boot
path, but it is not required by these milestones.

Week 7 schedules two ring-0 kernel tasks sharing one address space. Do not
describe them as isolated user processes. Ring 3, syscall entry, safe user
copies, per-process address spaces, user ELF loading, and IPC remain Week 8.
These prepared artifacts do not change the current Week 1 resume point,
complete a confidence gate, or establish learner mastery.

### 2026-10-06 — Continuous ToyOS Weeks 8–9 prepared

Weeks 8 and 9 are prepared as learner-facing source packages and as stable
profiles of the same `projects/toyos/` kernel:

- `08-user-mode-syscalls-and-ipc/` adds one ring-3 process, a process-owned
  address space, embedded ELF loading, bounded user copies, a small
  syscall/descriptor model, and a 64-byte pipe.
- Week 8 deliberately uses a DPL3 `int 0x80` interrupt gate as its educational
  syscall ABI. Do not describe it as a `SYSCALL`/`SYSRET` path. Fork/exec,
  blocking or shared-memory IPC, and implemented signal delivery remain
  absent.
- `09-filesystems-and-virtual-devices/` adds a tiny ramfs/VFS and a QEMU EDU
  path covering PCI bus-0 discovery, BAR0 mapping, and checked MMIO access.
- Week 9 does not implement an actual block layer, page cache, journaling,
  device IRQ operation, or DMA. Its storage-stack and IRQ/DMA material marks
  conceptual or future boundaries rather than implemented behavior.
- `CONFIG_MILESTONE=8` and `CONFIG_MILESTONE=9` preserve the new profiles
  alongside Weeks 6–7; do not fork the kernel per week.

These are prepared artifacts, not learner progress. Keep the authoritative
resume point at Week 1 and do not infer mastery, confidence, time, or a
completed foundation gate.

### 2026-10-07 — Linux system-programming Weeks 10–11 prepared

Weeks 10 and 11 are prepared as learner-facing source packages:

- `10-linux-processes-and-signals/` covers Linux processes, `fork`/`exec`,
  waiting and process lifetime, process groups/sessions, signals and safe
  handlers, `/proc`, `strace`, and GDB evidence.
- `11-threads-and-concurrency/` covers pthread lifecycle and ownership, data
  races, mutexes, condition-variable queues, C11 atomics/memory ordering,
  deadlock, false sharing, and concurrency debugging.
- `projects/linux-system-programming/` is their shared C17/POSIX lab. Keep its
  tests bounded, offline-first, reproducible, and focused on
  predict → run/observe → explain.

Optional analysis tooling must not become a hidden prerequisite. The prepared
host/runtime cannot run ThreadSanitizer, so report that check as unavailable or
`SKIP`; do not claim a clean TSan run or treat its absence as failed core
evidence. `strace`, GDB, Valgrind, and other sanitizers are also supplementary
to the deterministic suites.

These packages are prepared, not mastered. The authoritative current module
remains Week 1, and no confidence gate, learner status, time, or completion is
advanced by their existence.

### 2026-10-15 — Kernel source teaching sequence

For kernel mechanism lessons, teach the minimum required C/assembly syntax
first, then Linux 0.12 as the small visible implementation, explain the
pressure that caused the design to evolve, identify what ToyOS does or does
not implement, and only then read Linux 6.12/current source. Linux 5.10 is not
the primary modern reference. Prefer short verified excerpts from local
Linux 6.12 at commit `adc218676eef25575469234709c2d87185ca223a`.

### 2026-10-15 — Visual learning policy

The user requested relevant pictures and diagrams because visual explanations
make the material easier and more enjoyable to learn. Add visuals in place at
the section where they explain a path, hierarchy, state transition, ownership
relationship, or comparison. Do not regenerate otherwise accepted prose.
Week 1 was the visual-format test; Weeks 13 and 14 apply the same policy with
fifteen accessible SVGs each. Weeks 2–12 still need a targeted visual audit.

### 2026-10-15 — Weeks 12–14 prepared

Week 12 now covers Linux I/O and readiness with `projects/linux-io/`.
Week 13 covers virtual memory, including zones, buddy allocation, and NUMA,
with `projects/linux-vm/`. Week 14 covers kernel entry, exceptions,
interrupts, deferred work, and context/sleepability rules with
`projects/linux-kernel-contexts/`. GCC and Clang deterministic suites passed,
the generated PDFs were checked, and Week 13–14 source excerpts were verified
against the pinned Linux 6.12 tree. These are prepared modules, not evidence
of learner mastery.

### 2026-10-15 — Scheduler boundary and next module

Week 14 intentionally stops after wakeup/reschedule context. Scheduler
evolution and selection belong to the unprepared Week 15. That module must
connect Linux 0.12, ToyOS, historical scheduler evolution, and Linux
6.12/current fair EEVDF, RT, deadline, topology, NUMA, cgroup, and
virtualization behavior with bounded measurement evidence.

### 2026-10-15 — Branch consolidation

The completed Week 1 visual and Weeks 10–14 preparation branches were
fast-forwarded into `master`, their merged `test/*` branches were removed,
and local `master` was pushed to remote `jdssh` at commit `3c3e905`. The
separate `test/c-practice-track` worktree and its untracked learner files were
not modified.

### 2026-10-29 — Week 15 scheduler evolution prepared

`15-linux-scheduler-evolution/` and `projects/linux-scheduler/` are prepared.
The module follows the required syntax → Linux 0.12 → evolution → ToyOS →
Linux 6.12/current order and covers the task-state loop, wait/wakeup,
per-CPU runqueues, selection/context switching, O(1)/CFS historical context,
Linux 6.12 EEVDF, scheduler classes, SMP placement, topology, NUMA, cgroups,
KVM relationships, and scheduler debugging. It has fifteen accessible SVG
diagrams, seven quizzes/wrappers, bounded strict-C labs, and a consolidated
PDF. Generation and deterministic test success do not advance the Week 1
resume point or establish scheduler mastery.

### 2026-10-29 — Week 2–3 visual passes

Weeks 2 and 3 now each contain one overview roadmap and two distinct,
topic-specific SVG diagrams per day. The visual additions were inserted into
the existing lessons without regenerating their prose. Week 2 diagrams cover
assembly/ABI, ISA comparison, locality/cache organization, layout/endianness,
NUMA, and C representation. Week 3 diagrams cover pointers/layout/lifetime,
qualifiers/atomics, object files/relocations, linking, ELF loading, startup,
and exit. Dedicated visual retrofit remains pending for Weeks 4–12.

### 2026-10-29 — Week 4 visual pass

Week 4 now contains one causal roadmap and two distinct, topic-specific SVG
diagrams per day. They connect MOSFET channel control, CMOS restoring gates,
delay/power, SRAM/DRAM, sequential timing/metastability, RTL simulation, and
synthesis/physical-design boundaries without replacing the existing lesson
prose. Dedicated visual retrofit remains pending for Weeks 5–12.

### 2026-10-29 — Week 5 visual pass

Week 5 now contains one ownership roadmap and two distinct, topic-specific
SVG diagrams per day. They connect RV32I decoding and architectural state to
datapath/control, commit boundaries, pipelining, hazards, cache/TLB/MMU
behavior, precise faults, and physical implementation layers without
replacing the existing lesson prose. Dedicated visual retrofit remains
pending for Weeks 6–12.

### 2026-10-30 — Weeks 6–12 visual retrofit completed

Weeks 6–12 now each contain one overview roadmap and two distinct,
topic-specific SVG diagrams per day. The additions cover ToyOS boot,
exceptions, memory, scheduling, user mode, syscalls, IPC, filesystems, PCI and
MMIO, then Linux processes, signals, concurrency, I/O, readiness, and
debugging evidence. Existing lesson prose was preserved. All PDFs and EPUBs
were rebuilt with embedded visuals. Week 12 required an additional
renderer-specific typography correction after PDF inspection exposed SVG
font-shorthand scaling; all Week 12 SVGs now use explicit font properties.

### 2026-11-04 — Week 16 kernel synchronization and RCU prepared

`16-kernel-synchronization-memory-ordering-and-rcu/` and
`projects/linux-kernel-sync/` are prepared. The module follows the required
syntax → Linux 0.12 → evolution → ToyOS → Linux 6.12/current sequence and
covers primitive selection by execution context, atomics and memory
ordering, spinlocks, sleeping locks and priority inheritance, refcounts,
seqcounts, per-CPU state, RCU publication/grace periods/reclamation, lockdep,
KCSAN, and RCU-stall debugging boundaries. It contains fifteen accessible
SVG diagrams, seven quizzes/wrappers, bounded strict-C labs, and read-only
pinned-source checks. Preparation and test success do not advance the Week 1
resume point or establish synchronization mastery.
