#ifndef WIDTH_H
#define WIDTH_H
#include <stdbool.h> // this was the most painful part of my life honestly i f3cked up ts like 50 times until i got it right 

static inline const char *skip_ansi(const char *s) {
    if (*s == '\033' && s[1] == '[') {
        s += 2;
        while (*s && !((*s >= 'A' && *s <= 'Z') || (*s >= 'a' && *s <= 'z'))) s++;
        return *s ? s : s - 1;
    }
    return s;
}

int visual_width(const char *s) { // idk some random utf8 char counter so i can paste the right padding into the terminal for logo lmao
    int w = 0;
    
    for (; *s; s++) {
        if (*s == '\033') { s = skip_ansi(s); continue; }
        if ((*s & 0xC0) != 0x80) w++;} // well this is supposed to count bytes without the extra ones so to paste ascii art fr
    return w;
}

int max_visual_width(const char *s) { // same thing applies for this but it gets the max VISUAL width not all bytes aswell
    int max_w = 0, cur_w = 0;
    for (; *s; s++) {
        if (*s == '\033') { s = skip_ansi(s); continue; }
        if (*s == '\n') {
            if (cur_w > max_w) max_w = cur_w;
            cur_w = 0;
        } else if (*s != '\r' && (*s & 0xC0) != 0x80) {
            cur_w++;
        }
    }
    return cur_w > max_w ? cur_w : max_w;
}
// I DONT WANT TO TOUCH THIS FILE EVER AGAIN
#endif