#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#define FB_WIDTH  80
#define FB_HEIGHT 25
#define FB_SCREEN_SIZE   (FB_WIDTH * FB_HEIGHT)

enum vga_colours {
    BLACK = 0,
    BLUE = 1,
    GREEN = 2,
    CYAN = 3,
    RED = 4,
    MAGENTA = 5,
    BROWN = 6,
    LIGHT_GREY = 7,
    DARK_GREY = 8,
    LIGHT_BLUE = 9,
    LIGHT_GREEN = 10,
    LIGHT_CYAN = 11,
    LIGHT_RED = 12,
    LIGHT_MAGENTA = 13,
    YELLOW = 14,
    WHITE = 15
};

/* Primitives */
void fb_sync_cursor(void);
void fb_move_cursor(unsigned short pos);
void fb_write_cell(unsigned short i, char c, unsigned char fg, unsigned char bg);

/* Screen Control */
void fb_move(unsigned short x, unsigned short y);
void fb_set_colour(unsigned char fg, unsigned char bg);
void fb_clear(void);
void fb_scroll(void);

/* Text and number output */
void fb_put_char(char ch);
void fb_put_str(const char *str);
void fb_newline(void);
void fb_backspace(void);
void fb_forward(void);

#endif