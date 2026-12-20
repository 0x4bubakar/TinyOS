#ifndef INCLUDE_BUFFER_H
#define INCLUDE_BUFFER_H

#include "types.h"

#define INPUT_BUFFER_SIZE 256

/* Push a character into the ring buffer (called from keyboard interrupt handler) */
void buffer_put(u8int c);

/* Pop and return one character from the buffer, or -1 if empty */
s32int getc(void);

/* Read characters via getc() into buf until '\n' or (max_len - 1) chars are stored */
s32int readline(u8int *buf, u32int max_len);

#endif /* INCLUDE_BUFFER_H */