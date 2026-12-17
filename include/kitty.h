#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <path.h>
static void print_b64(const unsigned char *in, size_t len) {
    static const char T[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    for (size_t i = 0; i < len; i += 3) {
        unsigned v = (unsigned)in[i] << 16;
        if (i + 1 < len) v |= (unsigned)in[i + 1] << 8;
        if (i + 2 < len) v |= (unsigned)in[i + 2];

        putchar(T[(v >> 18) & 63]);
        putchar(T[(v >> 12) & 63]);
        putchar(i + 1 < len ? T[(v >> 6) & 63] : '=');
        putchar(i + 2 < len ? T[v & 63] : '=');
    }
}

int kitty_show_png_path(const char *path) {
    char* abs_path = filepath("image.png");
fputs("\033[6A", stdout); // only up\

    fputs("\033_Ga=T,f=100,t=f,q=2,r=2;", stdout);
    print_b64((const unsigned char *)abs_path, strlen(abs_path));
    fputs("\033\\\n", stdout);
fputs("\r\033[6B", stdout);

    fflush(stdout);
    return 0;
}
