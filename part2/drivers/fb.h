#ifndef INCLUDE_FB_H
#define INCLUDE_FB_H

#include "types.h"

void fb_clear(void);
void fb_write_char(char c);
void fb_write_string(const char *str);
void fb_backspace(void);
void fb_newline(void);

#endif 
