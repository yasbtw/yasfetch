#include <stdio.h>
#include <string.h>
#include <sys/utsname.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include "logo.h"
#include "uptime.h"
#include "mem.h"
#include "template.h"

#define RESET   "\033[0m"
#define RED   "\033[1;31m"
#define BOLD_GRAY  "\033[1;90m"
#define ROW(color, label, fmt) color label ": " RESET fmt "\n"
#define ACCENT     BOLD_GRAY
struct utsname u;



    char *filepath(char* file){
        static char path[256];
            ssize_t len = readlink("/proc/self/exe", path, sizeof(path) - 1);
        if (len == -1) return "Can't locate image";
        path[len] = '\0';
        char *slash = strrchr(path, '/');
        if (slash) strcpy(slash + 1, file);
        return path;
    }
char *get_inf(){
    if (uname(&u) != 0) return "UName couldn't load"; // Hardcoded uh info for NOW i will add them into a seperate file later

    mem_info_t mem;
    get_mem_info(&mem);
    long up = get_uptime();

    char uptime_str[32];
char mem_str[32];

snprintf(uptime_str, sizeof(uptime_str), "%lluh %llum",
         UPTIME_HOURS(up), UPTIME_MINUTES(up));

snprintf(mem_str, sizeof(mem_str), "%.2f GiB / %.2f GiB",
         mem.used_gb, mem.total_gb);

    const char *vars[256] = {
    ['h'] = u.nodename,
    ['o'] = "CachyOS",
    ['k'] = u.release,
    ['s'] = "bash",
    ['u'] = uptime_str,
    ['m'] = mem_str,
    ['a'] = ACCENT,   // Bonus: supports colors too!
    ['r'] = RESET
};

    // but the logo is dynamic it reads it soo i still dont know how i will implement the placeholders for the info aka %info%, %machine% into its own file
  //  static char inf[256];
        
    //     snprintf(inf, sizeof(inf),
    //         "\n\n"
    //          "yas@%s\n"
    //     ROW(ACCENT,  "Kernel", "%s %s")
    //     ROW(ACCENT,   "Shell",  "bash")
    //     ROW(ACCENT,    "Uptime", "%lluh %llum")
    //     ROW(ACCENT, "Mem",    "%.2f gb/ %.2f gb"),
    //          u.nodename, u.sysname, u.release,
    //           UPTIME_HOURS(uptime), UPTIME_MINUTES(uptime),
             
    //          mem.used_gb, mem.total_gb);

static char inf[2048];
render_tmpl(inf, sizeof(inf), filepath("template.txt"), "", vars);

    return inf;//inf;
}


char *fetch(char *p, char *fil){
    

    FILE *file = fopen(filepath(fil), "r");
    if (!file) return "Couldn't open file";

    static char output[5000] = "\n\n";
    char line[256];
        
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = 0;
        char *info_line = strsep(&p, "\n");
        size_t used = strlen(output);
        snprintf(output + used, sizeof(output), "%-20s\t%s\n", line,  info_line ? info_line : "");
    }
    fclose(file);
    return output;
}
