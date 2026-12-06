#include <time.h>
static inline long get_uptime(void) {
    struct timespec ts;
    // CLOCK_BOOTTIME includes time spent suspended (matches sysinfo.uptime)
    if (clock_gettime(CLOCK_BOOTTIME, &ts) == 0) {
        return ts.tv_sec;
    }
    return -1;
}

#define UPTIME_HOURS(snap)   ((snap) / 3600LL)
#define UPTIME_MINUTES(snap) (((snap) % 3600ULL) / 60ULL)