#include "fb.h"
#include "types.h"
#include "io.h"

#define FB_ADDRESS   0xB8000
#define FB_ROWS      25
#define FB_COLUMNS   80

#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT    0x3D5
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND  15

static volatile u16int *fb = (u16int *)FB_ADDRESS;
static u8int fb_foreground = LIGHT_GREY;
static u8int fb_background = BLACK;
static u8int cursor_row = 0;
static u8int cursor_col = 0;

static u16int fb_create_entry(char c, u8int fg, u8int bg) {
    u8int attribute = (bg << 4) | (fg & 0x0F);
    return ((u16int)attribute << 8) | (u8int)c;
}

static void fb_move_cursor_internal(u16int position) {
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, (u8int)(position >> 8));
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, (u8int)(position & 0xFF));
}

static void fb_update_cursor(void) {
    u16int pos = (u16int)cursor_row * FB_COLUMNS + cursor_col;
    fb_move_cursor_internal(pos);
}

static void fb_scroll_if_needed(void) {
    if (cursor_row < FB_ROWS) {
        return;
    }

    /* Scroll everything up by one row */
    for (u32int row = 1; row < FB_ROWS; row++) {
        for (u32int col = 0; col < FB_COLUMNS; col++) {
            fb[(row - 1) * FB_COLUMNS + col] = fb[row * FB_COLUMNS + col];
        }
    }

    /* Clear last row */
    for (u32int col = 0; col < FB_COLUMNS; col++) {
        fb[(FB_ROWS - 1) * FB_COLUMNS + col] = fb_create_entry(' ', fb_foreground, fb_background);
    }

    cursor_row = FB_ROWS - 1;
}

void fb_clear(void) {
    for (u32int row = 0; row < FB_ROWS; row++) {
        for (u32int col = 0; col < FB_COLUMNS; col++) {
            fb[row * FB_COLUMNS + col] = fb_create_entry(' ', fb_foreground, fb_background);
        }
    }
    cursor_row = 0;
    cursor_col = 0;
    fb_update_cursor();
}

void fb_newline(void) {
    cursor_col = 0;
    cursor_row++;
    fb_scroll_if_needed();
    fb_update_cursor();
}

void fb_backspace(void) {
    if (cursor_col == 0) {
        if (cursor_row == 0) {
            fb_update_cursor();
            return;
        }
        cursor_row--;
        cursor_col = FB_COLUMNS - 1;
    } else {
        cursor_col--;
    }

    fb[cursor_row * FB_COLUMNS + cursor_col] = fb_create_entry(' ', fb_foreground, fb_background);
    fb_update_cursor();
}

void fb_write_char(char c) {
    if (c == '\n') {
        fb_newline();
        return;
    } else if (c == '\b') {
        fb_backspace();
        return;
    }

    fb[cursor_row * FB_COLUMNS + cursor_col] = fb_create_entry(c, fb_foreground, fb_background);
    cursor_col++;

    if (cursor_col >= FB_COLUMNS) {
        cursor_col = 0;
        cursor_row++;
    }

    fb_scroll_if_needed();
    fb_update_cursor();
}

void fb_write_string(const char *str) {
    while (*str) {
        fb_write_char(*str++);
    }
}
