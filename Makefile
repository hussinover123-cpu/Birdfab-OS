CROSS_COMPILE ?= x86_64-linux-gnu-
CC := $(CROSS_COMPILE)gcc
LD := $(CROSS_COMPILE)ld
CFLAGS := -std=gnu11 -O2 -Wall -Wextra -Werror \
          -ffreestanding -fno-stack-protector -fno-pic -fno-pie \
          -m64 -mno-red-zone -mcmodel=kernel
LDFLAGS := -nostdlib -static -z max-page-size=0x1000 -T linker.ld

.PHONY: all kernel iso iso-image clean
all: kernel

kernel: build/kernel.elf

build/kernel.o: kernel/kernel.c kernel/limine_min.h
	mkdir -p build
	$(CC) $(CFLAGS) -Ikernel -c kernel/kernel.c -o $@

build/kernel.elf: build/kernel.o linker.ld
	$(LD) $(LDFLAGS) $< -o $@

iso: iso-image

iso-image: build/kernel.elf
	test -d limine || (echo "Missing ./limine. Clone the Limine v9.x-binary branch first."; exit 1)
	mkdir -p build/iso/boot build/iso/EFI/BOOT
	cp build/kernel.elf build/iso/boot/kernel.elf
	cp limine/limine-bios.sys build/iso/
	cp limine/limine-bios-cd.bin build/iso/boot/
	cp limine/limine-uefi-cd.bin build/iso/boot/
	cp limine/BOOTX64.EFI build/iso/EFI/BOOT/
	cp limine.conf build/iso/
	xorriso -as mkisofs -R -r -J \
	  -b boot/limine-bios-cd.bin -no-emul-boot -boot-load-size 4 -boot-info-table \
	  --efi-boot boot/limine-uefi-cd.bin -efi-boot-part --efi-boot-image \
	  --protective-msdos-label build/iso -o build/birdfab-os-0.5-x86_64.iso
	./limine/limine bios-install build/birdfab-os-0.5-x86_64.iso

clean:
	rm -rf build
