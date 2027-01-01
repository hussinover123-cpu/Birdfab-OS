# BIRDFAB OS 0.5 — GitHub Build Starter

BIRDFAB OS is an experimental 64-bit x86_64 kernel starter using the Limine boot protocol.

## Current milestone
- Freestanding C kernel entry point.
- Requests a bootloader-provided 32-bit RGB framebuffer.
- Draws a simple BIRDFAB startup screen directly to the framebuffer.
- GitHub Actions builds a bootable BIOS/UEFI ISO and uploads it as a workflow artifact.

## Important limitations
This is **not yet a complete operating system**. It does not currently include a scheduler,
memory manager, filesystem, keyboard/mouse input, networking, audio, GPU acceleration,
security model, apps, or a desktop/window manager.

**Tablet compatibility:** this build targets x86_64 PCs and virtual machines. It will not boot
on the Lenovo Tab M10 (ARM64). Do not flash this ISO to the tablet or install it on a real PC.

## Build from GitHub (no local compiler needed)
1. Create a new public or private repository named `birdfab-os` on GitHub.
2. Extract this ZIP on your device.
3. Upload the *contents* of this folder to the repository root. Make sure `.github/workflows/build.yml`
   is included. If using GitHub's web upload, upload the files and folders while preserving the
   `.github/workflows/` directory structure.
4. Open the repository's **Actions** tab.
5. Select **Build BIRDFAB OS 0.5**, then choose **Run workflow** (or push a commit to `main`).
6. When the run succeeds, open the run and download the artifact named
   `BIRDFAB-OS-0.5-x86_64-ISO`.

## Test safely
Use the ISO in a virtual machine such as QEMU or VirtualBox. Keep it separate from your main
operating system. Do not write it to a USB drive for daily use or replace Windows.

## Build locally (optional)
A Linux environment with an x86_64 cross-compiler, binutils, Git, and xorriso is required.
Run `make iso`.

## Project layout
- `kernel/kernel.c` — kernel entry point and framebuffer drawing.
- `kernel/limine_min.h` — minimal Limine protocol structures used by this milestone.
- `linker.ld` — kernel linker layout.
- `limine.conf` — Limine boot menu entry.
- `.github/workflows/build.yml` — automatic GitHub Actions build.
- `Makefile` — optional local build commands.

## Next milestones
1. Add serial logging and basic exception handling.
2. Add physical memory map parsing and a page-frame allocator.
3. Add keyboard input and a simple text console.
4. Add a basic shell and storage support.
5. Only after hardware-specific research, create a separate ARM64 port for supported devices.
