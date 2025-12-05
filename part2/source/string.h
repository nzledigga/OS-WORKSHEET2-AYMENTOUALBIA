#ifndef INCLUDE_STRING_H
#define INCLUDE_STRING_H

#include "types.h"

u32int strlen(const char *str);
int strcmp(const char *s1, const char *s2);
int strncmp(const char *s1, const char *s2, u32int n);
void strcpy(char *dest, const char *src);
void strncpy(char *dest, const char *src, u32int n);

#endif 
