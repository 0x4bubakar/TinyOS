# Tools
AS := nasm
CC = gcc
LD := ld
GENISO := genisoimage
QEMU := qemu-system-i386

# File Locations
ASM_SOURCES := $(wildcard source/*.asm)
C_SOURCES := $(wildcard source/*.c)
DRIVER_C_SOURCES := $(wildcard drivers/*.c)
DRIVER_ASM_SOURCES := $(wildcard drivers/*.asm)

OBJECTS := \
	$(patsubst source/%.asm,%.o,$(ASM_SOURCES)) \
	$(patsubst source/%.c,%.o,$(C_SOURCES)) \
	$(patsubst drivers/%.c,%.o,$(DRIVER_C_SOURCES)) \
	$(patsubst drivers/%.asm,%.o,$(DRIVER_ASM_SOURCES))

LINKERSCRIPT := source/link.ld
KERNEL := iso/boot/kernel.elf
ISOIMG := os.iso
GRUBCFG := iso/boot/grub/menu.lst
ELTORITO := boot/grub/stage2_eltorito

# Flags
ASFLAGS := -f elf32
CFLAGS = -m32 -Idrivers -Isource -nostdlib -nostdinc -fno-builtin -fno-stack-protector -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c
LDFLAGS = -T $(LINKERSCRIPT) -melf_i386
ISOFLAGS = -R -b $(ELTORITO) -no-emul-boot -boot-load-size 4 -A os -input-charset utf8 -quiet -boot-info-table -o os.iso iso

# Create all dependencies if they do not exist
all: $(ISOIMG)

$(KERNEL): $(OBJECTS) $(LINKERSCRIPT) $(GRUBCFG)
	$(LD) $(LDFLAGS) $(OBJECTS) -o $@

$(ISOIMG): $(KERNEL)
	$(GENISO) $(ISOFLAGS)

%.o: drivers/%.c
	$(CC) $(CFLAGS) $< -o $@

%.o: source/%.c
	$(CC) $(CFLAGS) $< -o $@

%.o: source/%.asm
	$(AS) $(ASFLAGS) $< -o $@

%.o: drivers/%.asm
	$(AS) $(ASFLAGS) $< -o $@

# Run a QEMU virtual machine using the ISO file.
run: $(ISOIMG)
	$(QEMU) -nographic -boot d -cdrom $(ISOIMG) -m 32 -d cpu -D logQ.txt

# Delete all object files or compiled files.
clean:
	rm -rf $(OBJECTS) $(KERNEL) $(ISOIMG) logQ.txt

curses:
	$(QEMU) -display curses -monitor telnet::45454,server,nowait -serial stdio -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

sdl:
	$(QEMU) -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt -display sdl