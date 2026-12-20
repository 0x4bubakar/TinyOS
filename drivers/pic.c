#include "pic.h"
#include "io.h"

/** pic_remap:
 *  Remaps where the first interrupt is on the pic so that it doesn't clash with CPU exception interrupts. 
 *  @param offset1
 *  @param offset2  
 */
void pic_remap(s32int offset1, s32int offset2) {
    /* Save master and slave pics' interrupt masks */
    u8int mask1 = inb(PIC_1_DATA);
    u8int mask2 = inb(PIC_2_DATA);

    /* Start intialisation sequence - ICW1 */
    outb(PIC_1_COMMAND, PIC_ICW1_INIT | PIC_ICW1_ICW4);
    outb(PIC_2_COMMAND, PIC_ICW1_INIT | PIC_ICW1_ICW4);
    
    /* Set vector offsets so hardware irqs dont collide with CPU exceptions - ICW2*/
    outb(PIC_1_DATA, (u8int)offset1);
    outb(PIC_2_DATA, (u8int)offset2);
    
    outb(PIC_1_DATA, 0x04); // ICW3: tell Master PIC that there is a slave PIC at IRQ2 by sending bitmap 0000 0100
    outb(PIC_2_DATA, 0x02); // ICW3: tell Slave PIC its cascade identity - i.e. what socket on the master PIC it is plugged into 
    
    /* ICW4: set the cpu mode */
    outb(PIC_1_DATA, PIC_ICW4_8086);
    outb(PIC_2_DATA, PIC_ICW4_8086);

    /* restore the masks */
    outb(PIC_1_DATA, mask1);
    outb(PIC_2_DATA, mask2);
}

/** pic_acknowledge:
 *  Signals completion of an interrupt from either PIC 1 or PIC 2.
 *
 *  @param interrupt The number of the interrupt
 */
void pic_acknowledge(u32int interrupt) {
    if (interrupt < PIC_1_OFFSET || interrupt > PIC_2_END) {
        return;
    }

    if (interrupt >= PIC_2_OFFSET) {
        outb(PIC_2_COMMAND, PIC_ACKNOWLEDGE);
    }

    outb(PIC_1_COMMAND, PIC_ACKNOWLEDGE);
}