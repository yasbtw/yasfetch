#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    char template[192];
    char logo[192];
    char accent[192];
    char seperator[192];
    char format[2];
    int spacing;
    int padding;
} Config;

extern Config cfg;

int loadcfg(const char *path);

#endif
