
#include <sys/statvfs.h>

typedef struct {
    float total_gb;
    float used_gb;
} disk_info_t;

static inline char* disk_info(disk_info_t *out) {
    struct statvfs stat;
    if (statvfs("/", &stat) != 0) { return ""; }
    unsigned long long total = (unsigned long long)stat.f_blocks * stat.f_frsize;
    unsigned long long used = total - ((unsigned long long)stat.f_bfree * stat.f_frsize);
    out->used_gb = used / (1024.0 * 1024 * 1024);
    out->total_gb = total / (1024.0 * 1024 * 1024);
    return "";
}