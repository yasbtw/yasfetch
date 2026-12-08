#ifndef TEMPLATE_H
#define TEMPLATE_H

#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static inline void render_tmpl(char *out, size_t max, const char *path, const char *fallback, const char *vars[256]) {
    char raw[2048];
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    ssize_t n = (fd >= 0) ? read(fd, raw, sizeof(raw) - 1) : -1;
    if (fd >= 0) close(fd);
    raw[n > 0 ? n : 0] = '\0';

    size_t pos = 0;
    
    for (const char *p = (n > 0) ? raw : fallback; *p && pos < max - 1; p++) {

        if (*p == '%' && p[1]) {
            unsigned char k = (unsigned char)*++p;
            pos += vars[k] ? (size_t)snprintf(out + pos, max - pos, "%s", vars[k]) : (out[pos] = (char)k, 1);
        } else {
            out[pos++] = *p;
          //  if (*p == '\n' && p[1] && p[1] != '\n' && pos < max - 1) out[pos++] = '\t';

        }
    }
    out[pos] = '\0';
}
#endif
