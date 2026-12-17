#ifndef CPU_H
#define CPU_H
#include <cpuid.h>


#if defined(__x86_64__) || defined(__i386__)
#include <cpuid.h>

static inline const char *get_cpu_info(void) {
    static unsigned int cpu[13]; // 48 bytes + 4-byte null terminator
    if (__get_cpuid_max(0x80000000, 0) < 0x80000004) return "Unknown";

    __get_cpuid(0x80000002, &cpu[0], &cpu[1], &cpu[2],  &cpu[3]);
    __get_cpuid(0x80000003, &cpu[4], &cpu[5], &cpu[6],  &cpu[7]);
    __get_cpuid(0x80000004, &cpu[8], &cpu[9], &cpu[10], &cpu[11]);
    cpu[12] = 0;

    const char *p = (const char *)cpu;
    while (*p == ' ') p++; // Trim leading spaces (common on Intel)
    return p;
}
#else
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

static inline const char *get_cpu_info(void) {
    static char buf[512];
    int fd;
    ssize_t n;
    if ((fd = open("/sys/firmware/devicetree/base/model", O_RDONLY)) >= 0) {
        n = read(fd, buf, sizeof(buf) - 1);
        close(fd);
        if (n > 0) {
            buf[n] = '\0';
            return buf;
        }
    }
    if ((fd = open("/proc/cpuinfo", O_RDONLY)) >= 0) {
        n = read(fd, buf, sizeof(buf) - 1);
        close(fd);
        if (n > 0) {
            buf[n] = '\0';
            char *p = strstr(buf, "Hardware");
            if (!p) p = strstr(buf, "model name");
            if (!p) p = strstr(buf, "Processor");
            if (p && (p = strchr(p, ':'))) {
                p++;
                while (*p == ' ' || *p == '\t') p++;
                char *nl = strchr(p, '\n');
                if (nl) *nl = '\0';
                return p;
            }
        }
    }

    return "Unknown";
}
#endif

#endif
