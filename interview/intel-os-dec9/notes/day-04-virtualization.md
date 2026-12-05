# Day 4 — KVM, nested paging, and SEV-SNP

Companion reading: the KVM API (`Documentation/virt/kvm/api.rst` in the kernel tree) and AMD64 APM Volume 2, the SVM and SEV chapters. Verify symbols against `~/Documents/linux`, `origin/master`. Function names below are the stable ones. Line numbers are not.

**Parts 1 and 2 do not need the EPYC server.** Do them Sunday.

**Parts 3 and 4 are Monday**, on the EPYC box. That is where you confirm the files you actually touched. Do not fill those blanks from this note.

## Part 1 — Who actually runs the guest?

People say "QEMU is a type 2 hypervisor." Think about it for a moment…

**That sentence is the trap.** QEMU without KVM *emulates*. Your EPYC guests do not run that way. KVM is a **kernel module**. On AMD it executes the guest with SVM: `VMRUN`, and a control block called the **VMCB**. Intel's equivalent is VMX: `VMLAUNCH` / `VMRESUME`, and a **VMCS**. QEMU is the userspace process that allocates memory, loads the firmware, and issues ioctls on `/dev/kvm`.

```
QEMU                         KVM                         CPU
  KVM_CREATE_VM        →     a struct kvm
  KVM_CREATE_VCPU      →     a struct kvm_vcpu
  KVM_RUN              →     VMRUN
                              ... guest runs ...
                           ← VM exit
  handle the exit      ←     back in the kernel
  KVM_RUN again        →     VMRUN
```

Libvirt sits above QEMU. You have used it. You do not need its object model.

> KVM executes the guest. QEMU emulates the devices and owns the launch ioctls. A VM exit is the processor leaving guest mode. It is not a process context switch.

Why the CPU leaves guest mode: an I/O instruction, a `CPUID` or MSR the hypervisor must see, an interrupt, a nested page fault, or an explicit hypercall (`VMMCALL` on AMD). The hypervisor's kernel path runs, then `VMRUN` again. The guest's `task_struct` was not scheduled out. There is no guest `task_struct` on the host. The host task is QEMU.

<< FYI: "type 1 versus type 2" is a textbook split. If they ask, say this and stop: the hypervisor instructions run in the kernel; the device model is a user process. Do not pick a number and freeze. >>

### Try it — prove KVM is a module and QEMU is a process

On any machine where you have run a guest:

```
lsmod | grep kvm
ls -l /dev/kvm
ps -o pid,comm,args -C qemu-system-x86_64 | head
```

You want `kvm` and `kvm_amd` (or `kvm_intel`), a device node, and a QEMU process whose arguments name the firmware and the memory size. No guest running? The first two lines are enough. The third waits until Monday.

**Moral:** QEMU asks. KVM and the CPU run the guest. A VM exit returns to KVM, not to a scheduler decision.

### Your turn

1. What is in a VMCB that a VMCS also has to describe? Name three: guest state, host state to restore, and the reason for the exit.
2. Why is a VM exit not a context switch?
3. `KVM_RUN` returned. Who is on the CPU right now, the guest or QEMU's thread?

## Part 2 — Three addresses, two translations

Draw this before you read on. Three boxes.

```
guest virtual  --guest page tables-->  guest physical
guest physical --nested page tables--> host physical
```

The guest's own page tables translate **guest virtual** to **guest physical**. The guest OS thinks guest physical is real. It is not. Nested paging translates guest physical to **host physical**. AMD calls that NPT. Intel calls it EPT. The hardware walks both. Shadow page tables are the old software way: KVM built a combined table because the CPU could not. Your machines have the hardware. Say "shadow" only as the thing NPT replaced.

A **nested page fault** is an NPT miss. KVM handles it. The guest does not. A fault inside the guest, on the guest's own page tables, is the guest kernel's page fault. Different walk. Different owner.

The TLB caches those translations. Change a page-table entry and the matching TLB entry is stale until you invalidate it. On a switch of host process, CR3 does that for the host. A guest has its own. Do not mix the two sentences in the interview.

Now the device. The CPU's MMU translates program addresses. A device's DMA does not use that MMU. The **IOMMU** translates the address the device puts on the bus. AMD-Vi is AMD's. VT-d is Intel's.

> A guest physical address is not a legal DMA address unless the IOMMU maps it. Without that map, the device reads host memory the guest should never see.

<< Puzzle: the guest is correct, the NPT is correct, and a NIC still DMA's into the wrong page. Where are you looking? The IOMMU. Not the guest page tables. >>

### Try it — see the host side of a translation

```
grep -E 'svm|vmx|npt|ept' /proc/cpuinfo | head
# flags, not a paragraph. svm or vmx means the CPU can enter guest mode.
```

On the EPYC box Monday, add:

```
dmesg | grep -i -E 'SEV|SME|IOMMU' | head
```

**Moral:** guest virtual, guest physical, host physical. NPT or EPT is the second walk. The IOMMU is the walk for devices.

### Your turn

1. Who handles a nested page fault, the guest kernel or KVM?
2. The guest and the host both have a CR3. Which one is loaded while the guest is running?
3. Why can a device ignore the guest's page tables completely?
4. Exercise, Sunday, no server: `c/hr/d4-merge-ranges.c`. Join overlapping or touching page ranges. `n` can be `10^5` and the page numbers reach `10^15`, so the merge uses `long long`. `./run.sh d4`.

## Part 3 — SEV, SEV-ES, SNP (Monday, on the server)

Encryption and integrity are different promises. Don't collapse them.

**SEV** encrypts guest memory with a key the hypervisor does not hold. The guest's RAM is ciphertext to the host. The C-bit in the nested page table marks a page encrypted. Registers are still visible on a VM exit. The hypervisor can read `RAX`.

**SEV-ES** encrypts that register state too. On a VM exit the hypervisor does not see the guest GPRs. The guest copies out only what it chooses, through the **GHCB**: a shared page with a defined layout, used for `VMGEXIT`. Shared means the C-bit is off and the hypervisor may map it. The rest of the guest stays encrypted.

**SEV-SNP** adds integrity. Encryption alone does not stop the hypervisor from replaying an old ciphertext or aliasing two guest pages onto one frame. The **reverse map table** records, for each 4K page, who owns it (hypervisor, or a guest ASID) and whether it is immutable. A bad `RMPUPDATE` shows up as an RMP failure on VM exit, or as a guest fault that looks like memory corruption.

```
page state you must be able to say
  hypervisor-owned
  guest-owned, assigned, measured, immutable
  shared (GHCB, and anything both sides agree is not secret)
```

Reassignment is an explicit transition. It is not a store.

`guest_memfd` is the kernel object for **private** guest memory. It is not mapped into the host the way normal guest RAM is. KVM memory attributes mark a guest-physical range private or shared (`KVM_MEMORY_ATTRIBUTE_PRIVATE`). Making it private updates the RMP. Private to shared: the guest asks, KVM updates the attribute, the RMP entry goes back to the hypervisor, and the bytes are no longer secret.

Your port, said plainly. openEuler OLK-6.6 already had live migration and Hygon CSV. You brought the upstream private-memory and `guest_memfd` changes onto that tree and kept those paths working. You did not rewrite KVM. Across 5.10–6.8 the same idea had to match the distro tree, not current upstream line for line.

Intel, offered by you, not claimed as your work. TDX uses the same `guest_memfd` split. Integrity there is Secure EPT, not an RMP. The hypercall is `TDCALL`, not a GHCB `VMGEXIT`.

> SEV hides the bytes. SEV-ES hides the registers. SNP stops the hypervisor from lying about which page is which.

### Try it — Monday, read the feature off the box

```
grep -o -E 'sev[^ ]*|sme[^ ]*' /proc/cpuinfo | sort -u
ls /sys/module/kvm_amd/parameters/ | head
# sev, sev_es, sev_snp parameters exist when the module was built with them
```

Then the files **you** changed. `git log` on that tree, your name, the OLK-6.6 range. Write the paths in the tracker. If the list is short, the list is short.

**Moral:** private means guest-owned in the RMP and backed by `guest_memfd`. The GHCB is the one page that is supposed to be shared.

### Your turn

1. Why can the host not `mmap` private guest memory and read the plaintext?
2. What does a private-to-shared conversion do to the RMP entry?
3. What did you have to avoid breaking on OLK-6.6? Name both: live migration and Hygon CSV.
4. Which Intel structure replaces the RMP? Say you have not shipped it.

## Part 4 — The launch, and the bug (Monday)

SNP launch is three firmware calls, then a reset into encrypted memory.

```
SNP_LAUNCH_START     create the guest context
SNP_LAUNCH_UPDATE    for each page: encrypt, RMPUPDATE so the guest owns it, fold it into the measurement
SNP_LAUNCH_FINISH    publish the measurement
guest reset          starts in that memory, at the firmware entry
```

OVMF has to place, at addresses the launch and the guest agree on, the **CPUID page**, the **secrets page**, and the measured regions. If those GUIDs or the reset vector sit in the wrong place, QEMU and KVM can both look successful while the guest fetches the wrong bytes. Attestation changes if you move a measured page. That is how you prove the layout, not a `printk` that says "launched".

Your evidence, in the order you say it:

1. Symptom: the guest never reached the OS.
2. The launch ioctls returned success.
3. The RMP entries for those pages were present. So KVM did encrypt and assign.
4. The guest's first fetches did not match the map OVMF was built with.
5. The fix aligned that EDK2 layout with the launch contract.
6. Attestation confirmed it, because the measurement covers the layout.

Fill this on Monday from your notes, not from this page:

```
Region:
Address or GUID:
What the guest actually fetched:
```

<< If the bracket is still empty on Tuesday morning, you say "firmware layout" and the four evidence lines. You do not invent an offset. An invented GUID is worse than a gap. >>

### Try it — Monday, one page of the real tree

```
cd ~/Documents/linux   # or the OLK-6.6 tree, and say which
git grep -n "SNP_LAUNCH_UPDATE" origin/master -- arch/x86/kvm/ | head
git grep -n "guest_memfd" origin/master -- virt/kvm/ | head
```

You are confirming the path exists upstream. Your patch is the delta onto OLK-6.6. Say that difference out loud once you have the `git log`.

**Moral:** a successful ioctl means the RMP was updated. It does not mean the guest firmware and the measurement agree on where the secrets page is.

### Your turn

1. Launch ioctls succeeded and the guest fetches garbage. Why is that not "KVM encrypted the wrong pages" yet?
2. You move the secrets page by one 4K. What happens to the attestation report?
3. Speak the port in five minutes, then the launch in three. Notes closed. Record only the sentence that went vague.
4. Exercise, after the speak, not before: a tiny block table in C. Each block has an address, a size, and a state `PRIVATE` or `SHARED`. Reject a double free and a private-to-private "transition". No `malloc` per operation after the initial array. This is the state machine. It is not the kernel patch.
