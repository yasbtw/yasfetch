#include <sys/statvfs.h>
#include <stdio.h>

typedef struct {
    float total_gb;
    float used_gb;
} disk_info_t;

static inline char* disk_info(disk_info_t *out) {
    struct statvfs stat;

    // Query the root ("/") filesystem
    if (statvfs("/", &stat) != 0) {
        return "";
    }

    // Multiply block counts by the fragment size (f_frsize) to get bytes
    unsigned long long total = (unsigned long long)stat.f_blocks * stat.f_frsize;
   // unsigned long long available = (unsigned long long)stat.f_bavail * stat.f_frsize;
    unsigned long long used = total - ((unsigned long long)stat.f_bfree * stat.f_frsize);

  //  printf("Total: %.2f GB\n", total / (1024.0 * 1024 * 1024));
 //   printf("Used:  %.2f GB\n", used / (1024.0 * 1024 * 1024));
 //   printf("Free:  %.2f GB\n", available / (1024.0 * 1024 * 1024));
    out->used_gb = used / (1024.0 * 1024 * 1024);
    out->total_gb = total / (1024.0 * 1024 * 1024);
    return "";
}