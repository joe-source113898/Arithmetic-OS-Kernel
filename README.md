Arithmetic OS Kernel
===============

Overview
--------
This project is a freestanding x86 kernel built from scratch. It boots via GRUB, sets up protected mode, and provides a minimal multitasking environment featuring a VGA text console, interrupt/IRQ handling, a PIT-driven scheduler, and a PS/2 keyboard driver. A simple arithmetic shell allows you to type expressions like `12 + 5` or `10 - 3` and see the result directly on screen.

Memory Subsystem
----------------
- The kernel parses the Multiboot memory map during boot to build a rudimentary physical page allocator. Page-sized blocks can now be requested and freed by other subsystems instead of relying on ad-hoc static buffers.
- Paging is enabled early in `kernel_main`. A page directory and enough page tables to identity map the first 64 MB of RAM (or up to the top of the loaded kernel) are built dynamically before CR0.PG is set. This establishes the groundwork for higher-level virtual memory features and process isolation in later phases.

Prerequisites
-------------
- Cross compiler targeting `i686-elf` (typical tool names: `i686-elf-gcc`, `i686-elf-ld`, `i686-elf-objcopy`).
- `nasm` or another assembler supported by the cross GCC (GNU assembler via GCC is sufficient).
- `grub-mkrescue` and `xorriso` for ISO creation.
- `qemu-system-i386` (or Bochs) to test the kernel without hardware.

Build and Run
-------------
```sh
make            # builds build/kernel.bin
make run        # launches QEMU with the kernel
make iso        # optional: produces build/kernel.iso
```
Set `CROSS_PREFIX` if your cross toolchain uses a different triplet:
```sh
make CROSS_PREFIX=x86_64-elf-
```

Using the Arithmetic Shell
--------------------------
1. Boot the kernel in QEMU (`make run`).
2. Wait for the prompt `Shell aritmetica lista...` and type an expression such as `15 + 27` followed by Enter.
3. The shell echoes the result (e.g., `= 42`). Backspace editing is supported; invalid inputs produce a short help message.

Testing on Real Hardware
------------------------
1. Create the ISO: `make iso`.
2. Write `build/kernel.iso` to a USB drive using your preferred tool (`dd` on UNIX, Rufus on Windows, etc.). **Warning:** double-check the target device before writing.
3. On the HP Mini, ensure legacy USB/PS2 keyboard support is enabled in BIOS, then boot from the USB drive. GRUB should load the kernel directly into memory.

Notes for HP Mini Deployment
----------------------------
- The kernel currently supports only legacy PS/2 keyboard input; if your model exposes the keyboard through USB HID only, additional drivers will be required.
- No storage drivers are implemented. The kernel runs entirely from RAM as loaded by GRUB.
- Power management, APIC/HPET, and display modes beyond VGA text are not yet supported.

Cleaning
--------
```sh
make clean     # removes object files and binaries inside build/
make distclean # removes the entire build/ directory
```
