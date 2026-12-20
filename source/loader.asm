global loader
extern kmain                                    ; reference external function kmain                          

MAGIC_NUMBER        equ 0x1BADB002              ; the magic number used in the Multiboot v1 specification to denote where an OS is
FLAGS               equ 0x0                     ; no optional Multiboot features (i.e. memory maps or video mode setup)
CHECKSUM            equ -MAGIC_NUMBER           ; summing MAGIC_NUMBER, FLAGS and CHECKSUM gives 0, proving that the multiboot header in the kernel is legitimate and that the magic number isn't coincidental.
KERNEL_STACK_SIZE   equ 4096                    ; size of kernel stack is 4 KiB

section .bss
align 4                                         ; ensure the memory address is evenly divisible by 4 as standard ints, pointers, or push/pop operands are 4 bytes wide on 32-bit x86
kernel_stack:                                   ; the label "kernel_stack" refers to the beginning of memory
    resb KERNEL_STACK_SIZE                      ; reserve a stack for the kernel of 4096 bytes (4 KiB)

section .text
align 4                                         ; the memory addresses for the magic number, flags and checksum are multiples of 4. each memory location is a doubleword in size - i.e. 32 bits (4 bytes)
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

loader:                                         ; the loader label/entry point of the program that's defined in the linker script
    mov eax, 0xCAFEBABE                         ; move 0xCAFEBABE to the eax register
    mov esp, kernel_stack + KERNEL_STACK_SIZE   ; point esp to start of the stack, which is the end of the memory area
    call kmain                                  ; call external function kmain, passing control over from ASM to C

.hang:
    jmp .hang                                   ; loop forever