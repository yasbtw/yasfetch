#include <stdio.h>
#include <string.h>
#include <sys/utsname.h>
#include <unistd.h>
#include "logo.h"

struct utsname u;

char *get_inf(){
    if (uname(&u) != 0) return "UName couldn't load"; // Hardcoded uh info for NOW i will add them into a seperate file later
    // but the logo is dynamic it reads it soo i still dont know how i will implement the placeholders for the info aka %info%, %machine% into its own file
    static char inf[256];
        snprintf(inf, sizeof(inf),
            "\n\n"
             "yas@%s\n"
             "OS: CachyOS %s\n"
             "Kernel: %s %s\n"
             "Shell: bash\n",
             u.nodename, u.machine, u.sysname, u.release);

    return inf;
}

char *fetch(char *p, char *fil){
    char path[256];
    ssize_t len = readlink("/proc/self/exe", path, sizeof(path) - 1);
    if (len == -1) return "Can't locate image";
    path[len] = '\0';
    char *slash = strrchr(path, '/');
    if (slash) strcpy(slash + 1, fil);

    FILE *file = fopen(path, "r");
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
