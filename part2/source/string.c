#include "string.h"

u32int strlen(const char *str) {
    u32int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return (int)((unsigned char)*s1 - (unsigned char)*s2);
}

int strncmp(const char *s1, const char *s2, u32int n) {
    while (n && *s1 && (*s1 == *s2)) {
        s1++;
        s2++;
        n--;
    }
    if (n == 0) {
        return 0;
    }
    return (int)((unsigned char)*s1 - (unsigned char)*s2);
}

void strcpy(char *dest, const char *src) {
    while ((*dest++ = *src++) != '\0') {
    }
}

void strncpy(char *dest, const char *src, u32int n) {
    u32int i = 0;
    for (; i < n && src[i] != '\0'; i++) {
        dest[i] = src[i];
    }
    for (; i < n; i++) {
        dest[i] = '\0';
    }
}
