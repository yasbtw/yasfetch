#ifndef DISK_H
#define DISK_H

#include <sys/statvfs.h>

typedef struct {
    float total_gb;
    float used_gb;
} disk_info_t;

static inline void disk_info(disk_info_t *out) {
    struct statvfs stat;
    if (statvfs("/", &stat) != 0) {
        out->total_gb = 0.0f;
        out->used_gb  = 0.0f;
        return;
    }
    const float inv_gb = (float)stat.f_frsize * (1.0f / 1073741824.0f);
    out->used_gb  = (stat.f_blocks - stat.f_bfree) * inv_gb;
    out->total_gb = stat.f_blocks * inv_gb;
}

#endif
