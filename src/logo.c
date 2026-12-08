#include <stdio.h>
#include <string.h>
#include <sys/utsname.h>
#include <stdlib.h>
#include <sys/stat.h>

#include "logo.h"
#include "uptime.h"
#include "mem.h"
#include "template.h"
#include <width.h>

#define DEFAULT_TMPL "\n\n%a%n%r@%h\n %a⚙︎ Kernel%r: %k\n %a★ Terminal%r: %t\n %aλ WM%r: %w\n %a⏱ Uptime%r: %u\n %a≡ Mem%r: %m\n "
#define VARS_LIST { \
    ['n'] = getenv("USER") ?: "user", \
    ['t'] = getenv("TERM") ?: "unknown", \
    ['w'] = getenv("XDG_CURRENT_DESKTOP") ?: "tty", \
    ['h'] = u.nodename, \
    ['k'] = u.release, \
    ['u'] = uptime_str, \
    ['m'] = mem_str, \
    ['a'] = ACCENT, \
    ['b'] = RED, \
    ['r'] = RESET \
}

#define COLOR_LIST {\
    ['a'] = ACCENT,\
    ['b'] = RED, \
    ['r'] = RESET \
}

#define MAX_LOGO_SIZE (1024 * 1024) // 1 MiB max
#define RESET   "\033[0m"
#define RED   "\033[1;31m"
#define COLOR "\033[1;37m"
//#define BOLD_GRAY  "\033[1;90m"
//#define ROW(color, label, fmt) color label ": " RESET fmt "\n"
#define ACCENT     COLOR



struct utsname u;
struct stat st;
char *get_inf(char *path){
    if (uname(&u) != 0) return "UName couldn't load";
    mem_info_t mem;
    get_mem_info(&mem);
    long up = get_uptime();
    char uptime_str[32];
    char mem_str[32];
    snprintf(uptime_str, sizeof(uptime_str), "%lluh %llum", UPTIME_HOURS(up), UPTIME_MINUTES(up));
    snprintf(mem_str, sizeof(mem_str), "%.2f GiB / %.2f GiB", mem.used_gb, mem.total_gb);
    const char *vars[256] = VARS_LIST;
    static char inf[2048];
    render_tmpl(inf, sizeof(inf), path, DEFAULT_TMPL, vars);
    return inf;
}


char *fetch(char *p, char *fil){ // I got ts so messy sorry been working on it
    // got my hands so dirty with this fuck
    
    const char *logo[256] = COLOR_LIST;

    FILE *file = fopen(fil, "r");

size_t size = (file && fstat(fileno(file), &st) == 0 && st.st_size > 0) ? (size_t)st.st_size : 0;
size_t out_cap = (size * 2) + 2048;

if (size > MAX_LOGO_SIZE) {
    size = 0; 
       fclose(file);
        file = NULL;
} 
   
    char logo_buf[size];
    char *output = malloc(out_cap);
    char* l = malloc(out_cap);
    char *l_orig = l;
     
    if (!output) {
        if (file) fclose(file);
        return NULL;
    }

    int width = 0;
    if (file){
        
      size_t n = fread(logo_buf, 1, sizeof(logo_buf) , file);
      logo_buf[n] = '\0';
      fclose(file);
      width = max_visual_width(logo_buf)+3; // yes this was painful it caused my entire family to burn down in a fire that was caused by calculating visual width
      
   render(l, out_cap, logo_buf, logo);
    }// I FUCKING HATE CALCUJLATING WIDTHSIAOHOIASHDASHD)I
   // char *l = logo_buf[0] ? logo_buf : NULL;


size_t used = 0; // i count each char from here so it's O(n) not O(n^2) cus i used to lowkey strlen the entire string everytime i loop through a char
output[used++] = '\n';


while (l || p) {
     char *logo_line = l ? strsep(&l, "\n") : "";
     char *info_line = p ? strsep(&p, "\n") : "";
      if (!*logo_line && !*info_line && !l && !p) break;

    used += (size_t)snprintf(output + used, out_cap - used, "%s%*s%s\n", logo_line, width - visual_width(logo_line),"", info_line);
}

free(l_orig);
    return output;
}
