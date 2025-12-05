/* 2D framebuffer API for ws2 */

#ifndef FB_H
#define FB_H

/* Text mode size on the standard VGA framebuffer */
#define FB_WIDTH   80
#define FB_HEIGHT  25

/* Basic colour values */
#define FB_COLOR_BLACK         0x0
#define FB_COLOR_BLUE          0x1
#define FB_COLOR_GREEN         0x2
#define FB_COLOR_CYAN          0x3
#define FB_COLOR_RED           0x4
#define FB_COLOR_MAGENTA       0x5
#define FB_COLOR_BROWN         0x6
#define FB_COLOR_LIGHT_GREY    0x7
#define FB_COLOR_DARK_GREY     0x8
#define FB_COLOR_LIGHT_BLUE    0x9
#define FB_COLOR_LIGHT_GREEN   0xA
#define FB_COLOR_LIGHT_CYAN    0xB
#define FB_COLOR_LIGHT_RED     0xC
#define FB_COLOR_LIGHT_MAGENTA 0xD
#define FB_COLOR_LIGHT_BROWN   0xE
#define FB_COLOR_WHITE         0xF

/* 2D API */

void fb_set_color(unsigned char fg, unsigned char bg);
void fb_clear(void);

/* move cursor to (x,y) */
void fb_move(unsigned short x, unsigned short y);

/* print a single character at current cursor and advance */
void fb_putc(char c);

/* print a zero-terminated string at current cursor */
void fb_write(const char *str);

/* print a decimal integer */
void fb_write_dec(int value);

/* helper: print string at (x,y) */
void fb_write_at(const char *str, unsigned short x, unsigned short y);

#endif
