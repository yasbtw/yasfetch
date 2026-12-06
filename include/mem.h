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

static inline int get_mem_info(mem_info_t *out) {
    int fd = open("/proc/meminfo", O_RDONLY | O_CLOEXEC);
    if (fd < 0) return -1;

    char buf[256];
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    close(fd);
    if (n <= 0) return -1;
    buf[n] = '\0';

    unsigned long total_kb = 0;
    unsigned long avail_kb = 0;

    char *p_tot = strstr(buf, "MemTotal:");
    char *p_avl = strstr(buf, "MemAvailable:");
    if (!p_tot || !p_avl) return -1;

    // Keep sscanf parsing into unsigned long (since /proc/meminfo prints integers)
    sscanf(p_tot, "MemTotal: %lu kB", &total_kb);
    sscanf(p_avl, "MemAvailable: %lu kB", &avail_kb);

    // Convert once to float GiB using fast multiplication
    out->total_gb = (float)total_kb * (1.0f / 1048576.0f);
    out->used_gb  = (float)(total_kb - avail_kb) * (1.0f / 1048576.0f);
    return 0;
}
#endif