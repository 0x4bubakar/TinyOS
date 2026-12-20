#include "framebuffer.h"
#include "interrupts.h"
#include "hardware_interrupt_enabler.h"
#include "buffer.h"
#include "test.h"

void kmain(void) {
    // // u8int buf[INPUT_BUFFER_SIZE];
    // fb_clear();
    // fb_set_colour(WHITE, BLACK);
    // fb_put_str("Welcome to TinyOS!\n");
    // fb_put_str("Type something and press Enter:\n");

    //        fb_clear();
    //     fb_set_colour(WHITE, BLACK);
    //     fb_put_str("1: fb ok\n");

    //     interrupts_install_idt();
    //     fb_put_str("2: idt ok\n");

    //     enable_hardware_interrupts();
    //     fb_put_str("3: sti ok\n");
    
    // while (1) {
    //     // readline(buf, INPUT_BUFFER_SIZE);
    //     // fb_put_str("You typed: ");
    //     // fb_put_str((const char *)buf);
    //     // fb_newline();
    gfxtest();
}