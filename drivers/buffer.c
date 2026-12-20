#include "buffer.h"

static u8int ring_buffer[INPUT_BUFFER_SIZE];
static volatile u32int write_index = 0;
static volatile u32int read_index = 0;

void buffer_put(u8int c) {
    u32int next_write = (write_index + 1) % INPUT_BUFFER_SIZE;
    if (next_write == read_index) {
        /* Buffer full: drop incoming character to preserve ring invariants */
        return;
    }

    ring_buffer[write_index] = c;
    write_index = next_write;
}

s32int getc(void) {
    if (read_index == write_index) {
        return -1;
    }

    u8int c = ring_buffer[read_index];
    read_index = (read_index + 1) % INPUT_BUFFER_SIZE;
    return (s32int)c;
}

s32int readline(u8int *buf, u32int max_len) {
    u32int count = 0;

    if (buf == 0 || max_len == 0) {
        return 0;
    }

    while (count < max_len - 1) {
        s32int ch = getc();
        if (ch < 0) {
            /* No character ready yet: halt CPU until next interrupt */
            __asm__ volatile ("hlt");
            continue;
        }

        if ((u8int)ch == '\n') {
            break;
        }

        if ((u8int)ch == '\b') {
            if (count > 0) {
                count--;
            }
            continue;
        }

        buf[count++] = (u8int)ch;
    }

    buf[count] = '\0';
    return (s32int)count;
}