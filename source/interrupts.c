#include "interrupts.h"
#include "pic.h"
#include "io.h"
#include "framebuffer.h"
#include "keyboard.h"
#include "buffer.h"

#define INTERRUPTS_DESCRIPTOR_COUNT 256
#define INTERRUPTS_KEYBOARD 33
#define INPUT_BUFFER_SIZE 256

u8int input_buffer[INPUT_BUFFER_SIZE];
u8int buffer_index = 0;

struct IDTDescriptor idt_descriptors[INTERRUPTS_DESCRIPTOR_COUNT];
struct IDT idt;

u32int BUFFER_COUNT;

void interrupts_init_descriptor(s32int index, u32int address)
{
    idt_descriptors[index].offset_high = (address >> 16) & 0xFFFF; // offset bits 0-15
    idt_descriptors[index].offset_low = (address & 0xFFFF);        // offset bits 16-31

    idt_descriptors[index].segment_selector = 0x08; // the second (code) segment selector in gdt: one segment is 64b
    idt_descriptors[index].reserved = 0x00;

    idt_descriptors[index].type_and_attr = (0x01 << 7) | (0x00 << 6) | (0x00 << 5) | 0xe;
}

/*
Bit:    | 31        16  |   15  |   14  13  |   12  |   11  10  9   8   |   7   6   5   |   4   3   2   1   0   |
Content:| offset high   |   P   |   DPL     |   S   |   D and GateType  |   0   0   0   |   reserved            |

P   If the handler is present in memory or not
    1   =   present
    0   =   not present

    Set to 0 for unused interrupts or for paging


DPL Descriptor Privilege Level
    The privilege level the handler can be called from (0,1,2,3)


S   Storage Segment
    Set to 0 for interrupt gates

D   Size of gate
    1   =   32 bits
    0   =   16 bits
*/

void interrupts_install_idt() {
    interrupts_init_descriptor(INTERRUPTS_KEYBOARD, (u32int)interrupt_handler_33);

    idt.address = (s32int)&idt_descriptors;
    idt.size = sizeof(struct IDTDescriptor) * INTERRUPTS_DESCRIPTOR_COUNT;
    load_idt((s32int)&idt);

    /*pic_remap(PIC_PIC1_OFFSET, PIC_PIC2_OFFSET);*/
    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);

    // Unmask keyboard interrupt (IRQ1)
    outb(0x21, inb(0x21) & ~(1 << 1));
}

/* Interrupt handlers ********************************************************/
void interrupt_handler(__attribute__((unused)) struct cpu_state cpu, u32int interrupt, __attribute__((unused)) struct stack_state stack) {
    u8int input;
    u8int ascii;

    switch (interrupt) {
        case INTERRUPTS_KEYBOARD:
            while ((inb(0x64) & 1)) {
                input = keyboard_read_scan_code();
                // Only process if it's not a break code
                if (!(input & 0x80)) {
                    if (input <= KEYBOARD_MAX_ASCII) {
                        ascii = keyboard_scan_code_to_ascii(input);
                        if (ascii != 0) {
                            buffer_put(ascii);
                            // We have detected a backspace
                            if (ascii == '\b') {
                                // Remove the last character
                                fb_backspace();
                            }
                            // We have detected a newline
                            else if (ascii == '\n') {
                                // Move our position to a newline
                                fb_newline();
                            }
                            // We have detected a regular character
                            else {
                                // Add the new character to the display
                                fb_put_char(ascii);
                            }
                        }
                    }
                }
                buffer_index = (buffer_index + 1) % INPUT_BUFFER_SIZE;
            }
            pic_acknowledge(interrupt);
            break;
            
        default:
            break;
    }
}