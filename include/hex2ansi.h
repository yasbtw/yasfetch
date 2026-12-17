#ifndef HEX_H
#define HEX_H
#include <stdio.h>
#include <stdlib.h>

static int hex2ansi(const char *hex, char out[24]) {
    if (hex[0] == '#') hex++;

    char *end;
    unsigned long rgb = strtoul(hex, &end, 16);
    if (end - hex != 6 || *end != '\0') return -1;

    unsigned r = (rgb >> 16) & 0xff;
    unsigned g = (rgb >> 8)  & 0xff;
    unsigned b =  rgb        & 0xff;

    snprintf(out, 24, "\x1b[38;2;%u;%u;%um", r, g, b);
   return 0;
}
#endif
