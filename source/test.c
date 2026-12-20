#include "framebuffer.h"

void gfxtest(void) {
    fb_set_colour(MAGENTA, WHITE);
    fb_clear();
    fb_put_str("Welcome to TinyOS graphics test utility.\n");
    fb_put_str("Part 1: scrolling text check:\n\n");
    for (int i = 1; i <= 5; i++) {
        if (i % 2 == 0) {
            fb_set_colour(YELLOW, BLUE);
        } else {
            fb_set_colour(LIGHT_GREEN, BLACK);
        }
        fb_put_str("Lorem ipsum dolor sit amet, consectetur adipiscing elit. Cras quam purus, euismod vitae ante quis, mollis blandit ligula. Quisque non metus urna. Donec in leo nec elit luctus pulvinar eget id quam. Vivamus molestie, libero a interdum congue, libero felis hendrerit tortor, id ultricies purus diam eu purus. Integer nec eros sed tellus imperdiet dictum. Vivamus ac purus bibendum, molestie nisi in, pulvinar nulla. Proin ultrices porta ligula, a gravida lacus consequat sit amet. Praesent vitae lorem massa. Nam interdum, metus in posuere euismod, ex metus viverra nunc, sit amet venenatis velit risus non magna.\n");
        fb_put_str("Nunc tempor, nisi sit amet gravida tincidunt, est nisl luctus est, non fermentum felis dolor nec neque. Sed ante ligula, porta sed posuere laoreet, placerat et dui. Integer commodo mi in velit molestie, ut consequat eros semper. Quisque risus elit, lobortis et urna ut, volutpat mollis diam. Integer eu tempus massa, et dapibus sapien. Maecenas id nunc tincidunt, ultricies nisi vitae, rhoncus purus. Cras vitae vulputate dolor. Vivamus condimentum eget felis id fringilla. Pellentesque habitant morbi tristique senectus et netus et malesuada fames ac turpis egestas. Nulla non tempor eros. Phasellus dictum leo id elit dapibus tincidunt. Quisque vel purus consectetur, elementum ipsum a, hendrerit lacus. Sed eget ultrices dui, ac posuere nunc. Curabitur vel laoreet purus, tincidunt tempor elit.\n");
    }
    fb_set_colour(BLACK, WHITE);
    fb_clear();
    for (int i = 0; i < 15; i++) {
        int fg = 15 - i;
        int bg = i;

        fb_set_colour((unsigned char)fg, (unsigned char)bg);
        fb_put_str("Test is completed");
    }
    fb_set_colour(WHITE, BLACK);
}