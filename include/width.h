#ifndef WIDTH_H
#define WIDTH_H
#include <stdbool.h> // this was the most painful part of my life honestly i f3cked up ts like 50 times until i got it right 

int visual_width(const char *s) { // idk some random utf8 char counter so i can paste the right padding into the terminal for logo lmao
    int w = 0;
    for (; *s; s++) if ((*s & 0xC0) != 0x80) w++; // well this is supposed to count bytes without the extra ones so to paste ascii art fr
    return w;
}

int max_visual_width(const char *s) { // same thing applies for this but it gets the max VISUAL width not all bytes aswell
    int max_w = 0, cur_w = 0;
    for (; *s; s++) {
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