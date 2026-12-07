#include <stdio.h>
#include <string.h>
#include <sys/utsname.h>
#include <stdlib.h>
#include "logo.h"
#include "uptime.h"
#include "mem.h"
#include "template.h"
#include "path.h"
#define RESET   "\033[0m"
//#define RED   "\033[1;31m"
#define COLOR "\033[1;37m"
//#define BOLD_GRAY  "\033[1;90m"
//#define ROW(color, label, fmt) color label ": " RESET fmt "\n"
#define ACCENT     COLOR



struct utsname u;
char *get_inf(){
    if (uname(&u) != 0) return "UName couldn't load";

    mem_info_t mem;
    get_mem_info(&mem);

    long up = get_uptime();

    char uptime_str[32];
    char mem_str[32];
    snprintf(uptime_str, sizeof(uptime_str), "%lluh %llum", UPTIME_HOURS(up), UPTIME_MINUTES(up));
    snprintf(mem_str, sizeof(mem_str), "%.2f GiB / %.2f GiB", mem.used_gb, mem.total_gb);

    const char *vars[256] = {
    ['n'] = getenv("USER") ?: "user",
    ['t'] = getenv("TERM") ?: "unknown",
    ['w'] = getenv("XDG_CURRENT_DESKTOP") ?: "tty",
    ['h'] = u.nodename,
    ['k'] = u.release,
    ['u'] = uptime_str,
    ['m'] = mem_str,
    ['a'] = ACCENT,
    ['b'] = COLOR,
    ['r'] = RESET
};


    static const char *DEFAULT_TMPL =
    "yas@%h\n"
    "OS:     %o\n"
    "Kernel: %k\n"
    "Shell:  %s\n"
    "Uptime: %u\n"
    "Mem:    %m\n";
    static char inf[2048];
    render_tmpl(inf, sizeof(inf), filepath("template.txt"), DEFAULT_TMPL, vars);
    return inf;
}


char *fetch(char *p, char *fil){
    int logo_width = 24; 
    FILE *file = fopen(filepath(fil), "r");
    if (!file) return "Couldn't open file";
    static char output[5000];
    char line[256];
    // while (fgets(line, sizeof(line), file)) {
    //     line[strcspn(line, "\n")] = 0;
    //     char *info_line = strsep(&p, "\n");
    //     size_t used = strlen(output);
    //     snprintf(output + used, sizeof(output), "%-25s%s\n", line,  info_line ? info_line : "");
    // }
size_t used = 0;
char *has_line;
output[used++] = '\n';
while ((has_line = fgets(line, sizeof(line), file)) || p) {
    if (!has_line) line[0] = '\0';
    else           line[strcspn(line, "\n")] = '\0';

    char *info_line = p ? strsep(&p, "\n") : "";
    if (!has_line && !p && !*info_line) break;

    used += (size_t)snprintf(output + used, sizeof(output) - used, "%-25s%s\n", line, info_line);
}


    fclose(file);
    return output;
}
