/* framebuffer driver for ws2 */

#include "fb.h"

/* VGA text mode framebuffer base */
static unsigned short *const fb = (unsigned short *) 0x000B8000;

/* current cursor position and colour */
static unsigned short cur_x = 0;
static unsigned short cur_y = 0;
static unsigned char  cur_fg = FB_COLOR_LIGHT_GREY;
static unsigned char  cur_bg = FB_COLOR_BLACK;

/* I/O port helpers */
static inline void outb(unsigned short port, unsigned char value)
{
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

/* build attribute byte and full cell */
static unsigned char make_attr(void)
{
    return (cur_bg << 4) | (cur_fg & 0x0F);
}

static unsigned short make_cell(char c)
{
    return (unsigned short)c | ((unsigned short)make_attr() << 8);
}

/* ---- API implementation ---- */

void fb_set_color(unsigned char fg, unsigned char bg)
{
    cur_fg = fg & 0x0F;
    cur_bg = bg & 0x0F;
}

void fb_move(unsigned short x, unsigned short y)
{
    if (x >= FB_WIDTH || y >= FB_HEIGHT)
        return;

    cur_x = x;
    cur_y = y;

    unsigned short pos = (y * FB_WIDTH) + x;

    outb(0x3D4, 14);                
    outb(0x3D5, (pos >> 8) & 0xFF);
    outb(0x3D4, 15);                
    outb(0x3D5, pos & 0xFF);
}

void fb_clear(void)
{
    unsigned short cell = make_cell(' ');
    for (unsigned short y = 0; y < FB_HEIGHT; ++y) {
        for (unsigned short x = 0; x < FB_WIDTH; ++x) {
            fb[y * FB_WIDTH + x] = cell;
        }
    }
    fb_move(0, 0);
}

void fb_putc(char c)
{
    if (c == '\n') {
        cur_x = 0;
        if (++cur_y >= FB_HEIGHT)
            cur_y = 0;
        fb_move(cur_x, cur_y);
        return;
    }

    fb[cur_y * FB_WIDTH + cur_x] = make_cell(c);

    if (++cur_x >= FB_WIDTH) {
        cur_x = 0;
        if (++cur_y >= FB_HEIGHT)
            cur_y = 0;
    }

    fb_move(cur_x, cur_y);
}

void fb_write(const char *str)
{
    while (*str) {
        fb_putc(*str++);
    }
}

void fb_write_at(const char *str, unsigned short x, unsigned short y)
{
    fb_move(x, y);
    fb_write(str);
}

void fb_write_dec(int value)
{
    char buf[12];
    int i = 0;

    if (value == 0) {
        fb_putc('0');
        return;
    }

    if (value < 0) {
        fb_putc('-');
        value = -value;
    }

    while (value > 0 && i < 11) {
        int digit = value % 10;
        buf[i++] = (char)('0' + digit);
        value /= 10;
    }

    while (i--) {
        fb_putc(buf[i]);
    }
}
