<img width="711" height="650" alt="ICON711x650" src="https://github.com/user-attachments/assets/e4368a04-63fd-48e0-bd86-cd7d43b81b3a" />

# KpOS

KpOS is a small hobby operating system built from scratch for x86 (32-bit). It follows the Multiboot2 standard, boots with GRUB, and is written entirely by hand, from the boot code to the shell.

Current version: **v0.0.8**

## What it can do

- Boots with GRUB, with a graphical boot menu styled after a retro CRT
- Prints to a text-mode screen with scrolling
- Handles hardware interrupts through the IDT and PIC
- Reads the keyboard, including Shift, Ctrl, arrow keys, Delete, and a German layout
- Runs an interactive shell with:
  - a command table, argument parsing, and paged help
  - command history (Up and Down), line editing, and cursor movement
  - a customizable prompt, colors, and status marks
  - a full-screen text editor (`edit`)
- Stores files and folders on a disk with its own file system (KPFS v2):
  - folders, files, moving, renaming, and deleting (including whole folders)
  - copying files and folders (`cp`, `cp -r`), counting words (`wc`), and searching (`find`)
- Sleeps and suspends with an animated splash screen that restores the screen on wake
- Reads the memory map, allocates physical pages, and provides a kernel heap
- Powers off through ACPI (tested in QEMU) and reboots
- Includes system tools (`status`, `tree`, `hexdump`) and fun commands (`fortune`, `roll`, `beep`, `about`)

See [docs/commands.md](docs/commands.md) for every command and keyboard shortcut, and [docs/color-dock.md](docs/color-dock.md) for the color reference.

## Requirements

To build KpOS you need:

- `gcc` with 32-bit support (`gcc-multilib` on Ubuntu/Debian)
- `nasm`
- `ld` (GNU binutils)
- `grub-mkrescue` or `grub2-mkrescue` (the Makefile uses `grub2-mkrescue`)
- `grub-mkfont` or `grub2-mkfont`, to build the boot menu fonts
- DejaVu Sans Mono (`fonts-dejavu-core` on Ubuntu/Debian, `dejavu-sans-mono-fonts` on Fedora)
- `xorriso`, which GRUB uses to create the ISO
- `qemu-system-x86_64` to run it

## Build and run

```
make clean && make run
```

This builds the kernel, creates `build/kpos.iso`, creates a 1 MB disk image (`disk.img`) the first time, and starts QEMU with both.

To build the ISO without running it:

```
make iso
```

## Using a disk

KpOS reads a second drive attached as `disk.img`. The first `make run` creates it as a 1 MB file of zeros.

```
disks              check the disk
format yes         erase the disk and set up KPFS (erases everything)
ls                 list files and folders
help               list commands
```

Commands are listed in [docs/commands.md](docs/commands.md).

## Running the ISO yourself

```
qemu-system-x86_64 -cdrom KpOS-v0.0.8.iso -hda disk.img -m 128M
```

If you don't have a `disk.img`, create one with:

```
dd if=/dev/zero of=disk.img bs=512 count=2048
```

## Project layout

```
boot/                 Multiboot2 header and bootloader code
  boot.asm
  grub/grub.cfg       GRUB boot menu
  grub/themes/kpos/   Boot menu theme and background image
kernel/
  kernel.c            Kernel entry point
  cpu/                Interrupts, IDT, PIC, port I/O
  drivers/            Screen (VGA), keyboard, random numbers, ATA and block disk access
  shell/              Prompt, history, core commands, editor, splash screen
  tools/              Add-on tools with a registry in tools.c
  fs/                 KPFS file system (folders, files, IDs)
  acpi/               ACPI tables and power-off
  mm/                 Memory map, page allocator, heap
  lib/                Shared helpers (util) and memory functions
docs/
  commands.md         Command reference
  color-dock.md       Color reference
  filesystem.md       KPFS v1 specification (history)
  filesystem-v2.md    KPFS v2 specification
linker.ld             Memory layout for the kernel
Makefile              Build rules
```

## Adding a command

**Core commands** (in `kernel/shell/shell.c`): write a function with the signature `static void cmd_name(int argc, char **argv)`, add a prototype, and add a line to the `commands[]` table.

**Tools** (in `kernel/tools/`), which is the normal way to add features:

1. Create `kernel/tools/yourtool.c` with `void cmd_yourtool(int argc, char **argv)`.
2. Add its prototype to `tools.h`, and one line to `tool_table` in `tools.c`.
3. Add `build/yourtool.o` to `OBJS` in the Makefile.
4. Add it to `docs/commands.md`.

## Roadmap

- **v0.0.9:** Small improvements and more everyday commands
- **v0.1.0:** Graphics mode, starting with a framebuffer request through the Multiboot2 header
- **Later:** Growing the file table, USB storage, and a boot manager on top of GRUB

## Status and limits

KpOS is a pre-release. It has no user programs, no protection between programs, and no multi-line input outside the editor. Sleep and suspend keep the session in memory only, so a power cut loses it. Shutdown is tested in QEMU only, and the code hasn't been tested on real hardware.

Disks are supported as ATA devices with 28-bit addressing (up to 128 GB). Moving from KPFS v1 to v2 requires a one-time format.

## License

KpOS is licensed under the GNU General Public License v3.0. See [LICENSE](LICENSE) for the full text.