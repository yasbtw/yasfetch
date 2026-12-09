#ifndef CPU_H
#define CPU_H
#include <cpuid.h>

static inline char* get_cpu_info(){
    static unsigned int cpu[12];
    // unsigned int max_ext_level = __get_cpuid_max(0x80000000, NULL);
    // if (max_ext_level < 0x80000004) {
    //     return "";
    // }
        __get_cpuid(0x80000002, &cpu[0], &cpu[1], &cpu[2], &cpu[3]);
    __get_cpuid(0x80000003, &cpu[4], &cpu[5], &cpu[6], &cpu[7]);
    __get_cpuid(0x80000004, &cpu[8], &cpu[9], &cpu[10], &cpu[11]);
     return (char *)cpu;
}
#endif