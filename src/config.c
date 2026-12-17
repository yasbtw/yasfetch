#include "config.h"

#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    const char *key;
    char *dst;
    int *num;
} Field;

Config cfg = {
    .template   = "config/template.txt",
    .logo   = "config/logo.txt",
    .accent = "#FFFF00",
    .padding = 16,
    .seperator = ": ",
    .format = "%",
};

int loadcfg(const char *path) {
    int fd = open(path, O_RDONLY);
    if (fd < 0) return -1;

    char buf[4096];
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    close(fd);
    if (n < 0) return -1;
    buf[n] = '\0';

    Field fields[] = {
        { "template",    cfg.template,  NULL         },
        { "logo",   cfg.logo, NULL         },
        { "padding", NULL,      &cfg.padding },
            {"accent", cfg.accent},
            {"spacing", NULL, &cfg.spacing},
            {"seperator", cfg.seperator},
            {"format", cfg.format},

    };
    size_t nfields = sizeof(fields) / sizeof(fields[0]);

    const char *p = buf;
    while (*p) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
        if (!*p) break;

        const char *key = p;
        const char *eq = strchr(p, '=');
        if (!eq) break;

        const char *v = eq + 1;
        size_t key_len = (size_t)(eq - key);

        if (*v == '"') {
            const char *q1 = v + 1;
            const char *end = q1;
            while (*end && *end != '"' && *end != '\n' && *end != '\r') {
                end++;
            }
            if (*end != '"') {
                p = end;
                while (*p && *p != '\n') p++;
                continue;
            }
            size_t len = (size_t)(end - q1);
            for (size_t i = 0; i < nfields; i++) {
                if (fields[i].dst &&
                    strlen(fields[i].key) == key_len &&
                    memcmp(fields[i].key, key, key_len) == 0) {
                    if (len >= 192) return -1;
                    memcpy(fields[i].dst, q1, len);
                    fields[i].dst[len] = '\0';
                    break;
                }
            }
            p = end + 1;
        } else {
            char *num_end;
            long val = strtol(v, &num_end, 10);
            if (num_end != v) {
                for (size_t i = 0; i < nfields; i++) {
                    if (fields[i].num &&
                        strlen(fields[i].key) == key_len &&
                        memcmp(fields[i].key, key, key_len) == 0) {
                        *fields[i].num = (int)val;
                        break;
                    }
                }
            }
            p = num_end;
        }

        while (*p && *p != '\n') p++;
    }

    return 0;
}
