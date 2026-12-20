#include "framebuffer.h"
#include "io.h"

char *fb = (char *) 0x000B8000; /* Starting location of the framebuffer memory */
static unsigned char current_fg = WHITE;
static unsigned char current_bg = BLACK;
static unsigned short cursor_x = 0;
static unsigned short cursor_y = 0;

/** fb_sync_cursor:
 * Synchronise coordinates (cursor_x, cursor_y) with its offset, and move the cursor.
 */
void fb_sync_cursor(void) {
    unsigned short offset = cursor_y * FB_WIDTH + cursor_x;
    fb_move_cursor(offset);
}

/** fb_move_cursor:
 *  Moves the cursor of the framebuffer to the given position
 *
 *  @param pos The new position of the cursor
 */
void fb_move_cursor(unsigned short pos) {
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT,    ((pos >> 8) & 0x00FF));
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT,    pos & 0x00FF);
}

/** fb_write_cell:
 *  Writes a character with the given foreground and background to position i
 *  in the framebuffer.
 *
 *  @param i  The byte offset from the start address of fb
 *  @param c  The character
 *  @param fg The foreground color
 *  @param bg The background color
 */
void fb_write_cell(unsigned short i, char c, unsigned char fg, unsigned char bg) {
    fb[i] = c; /* Write the character in the leftmost 8 bits */
    fb[i + 1] = ((bg & 0x0F) << 4) | (fg & 0x0F); /* In the next 8 bits, write the foreground and background values next to each other, shifting both by 4 bits*/
}

/** fb_set_colour:
 *  Changes the current colours of the foreground and background.
 *  Note that this applies for text that is printed after calling this function.
 * 
 *  @param fg   The colour of the foreground (i.e. the text)
 *  @param bg   The background colour 
 */
void fb_set_colour(unsigned char fg, unsigned char bg) {
    current_fg = fg;
    current_bg = bg;
}

/** fb_move:
 *  Converts 2d x,y coordinates on the screen into an offset from the framebuffer start address.
 *  Calculates offset with the formula rownumber * width + columnnumber
 *  Also updates the cursor position with fb_move_cursor()
 * 
 *  @param x    The column value from 0-79
 *  @param y    The row value from 0-24
 */
void fb_move(unsigned short x, unsigned short y) {
    /* First check that provided coordinates are not out of bounds, otherwise make them the final index on either axis */
    if (x >= FB_WIDTH) {
        x = FB_WIDTH - 1;
    }

    if (y >= FB_HEIGHT) {
        y = FB_HEIGHT - 1;
    }

    cursor_x = x;
    cursor_y = y;
    /* Finally calculate the offset and move the cursor */
    fb_sync_cursor();
}

/** fb_clear:
 *  Loops over FB_SCREEN_SIZE cells using fb_write cell with a space and the 
 *  current background and foreground.
 * 
 *  Afterwards, it resets the cursor to 0,0 with fb_move.
 */
void fb_clear(void) {
    for (unsigned int i = 0; i < FB_SCREEN_SIZE * 2; i +=2 ) {
        fb_write_cell(i, ' ', current_fg, current_bg);
    }
    fb_move(0,0);
}

/** fb_scroll:
 *  Helper method used to scroll through the framebuffer.
 *  For our 80*25 display, this means:
 *  1. Copying rows 1-24 into rows 0-23
 *  2. Filling the bottom row (row 24) with whitespace
 * 
 *  This will be done by looping through every offset address, keeping in mind that
 *  each character takes 2 bytes.
 */
void fb_scroll(void) {
    /* Copy the cell below into the current cell */
    for (unsigned int i = 0; (i < (FB_HEIGHT - 1) * FB_WIDTH * 2); i += 2) {
        unsigned int src = i + FB_WIDTH * 2;
        unsigned char colours = (unsigned char)fb[src+1]; /* extract both bg and fg from the lower byte*/
        unsigned char fg = colours & 0x0F; /* extract fg colour from lower 4 bits of the lower byte*/
        unsigned char bg = (colours >> 4) & 0x0F; /* extract bg from upper 4 bits of the lower byte*/
        fb_write_cell(i, fb[i + FB_WIDTH * 2], fg, bg);
    }

    for (unsigned short col = 0; col < FB_WIDTH; col++) {
        fb_write_cell(((FB_HEIGHT - 1) * FB_WIDTH + col)* 2, ' ', current_fg, current_bg);
    }

    /* Set cursor to the left of the bottom row  */
    fb_move(0, FB_HEIGHT - 1);
}

/** fb_put_char
*   Writes a character at (cursor_x, cursor_y). Handles \n
*   by wrapping at FB_WIDTH, and scrolls upon reaching FB_HEIGHT
*/
void fb_put_char(char ch) {
    if (ch == '\n') {
        cursor_x = 0;
        cursor_y++;
        if (cursor_y >= FB_HEIGHT) {
            fb_scroll();
            cursor_x = 0;
            cursor_y = FB_HEIGHT -1;
        }
        fb_sync_cursor();
        return;
    }

    unsigned int offset = (unsigned int)(cursor_y * FB_WIDTH + cursor_x) * 2;
    fb_write_cell(offset, ch, current_fg, current_bg);

    cursor_x++;
    if (cursor_x >= FB_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }

    if (cursor_y >= FB_HEIGHT) {
        fb_scroll();
        cursor_x = 0;
        cursor_y = FB_HEIGHT - 1;
    } 

    fb_sync_cursor();
}

/** fb_put_str
 *  Writes a null terminated string to the framebuffer
*/
void fb_put_str(const char *str) {
    if (!str) {
        return;
    }

    for (unsigned int i = 0; str[i] != '\0'; i++) {
        fb_put_char(str[i]);
    }
}

void fb_newline(void) {
    fb_put_str("\n");
}

void fb_backspace(void) {
    fb_move(cursor_x - 1, cursor_y);
    fb_put_char(' ');
    fb_move(cursor_x - 1, cursor_y);
}

void fb_forward(void) {
    fb_move(cursor_x + 1, cursor_y);
}