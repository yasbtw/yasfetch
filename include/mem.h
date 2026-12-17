#ifndef MEM_H
#define MEM_H
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>


typedef struct {
    float total_gb;
    float used_gb;
} mem_info_t;


static inline unsigned long parse_kb(const char *p) {
    while (*p == ' ') p++;
    unsigned long val = 0;
    while (*p != ' ') val = val * 10 + (unsigned long)(*p++ - '0');
    return val;
}


static inline int get_mem_info(mem_info_t *out) {
    int fd = open("/proc/meminfo", O_RDONLY | O_CLOEXEC);
    if (fd < 0) return -1;

    char buf[96];
    ssize_t n = read(fd, buf, sizeof(buf));
    close(fd);
    if (n < 84) return -1;
    buf[n] = '\0';

    unsigned long total_kb = parse_kb(buf + 9);
    const char *nl1 = (const char *)memchr(buf + 27, '\n', 16);
    if (!nl1) return -1;
    const char *nl2 = (const char *)memchr(nl1 + 27, '\n', 16);
    if (!nl2) return -1;

    unsigned long avail_kb = parse_kb(nl2 + 14);
    const float inv_gb = 1.0f / 1048576.0f;
    
    out->total_gb = (float)total_kb * inv_gb;
    out->used_gb  = (float)(total_kb - avail_kb) * inv_gb;;
    return 0;
}


#endif
