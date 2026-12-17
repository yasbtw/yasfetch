#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/utsname.h>

#include "logo.h"
#include "mem.h"
#include "template.h"
#include "uptime.h"
#include "width.h"
#include "cpu.h"
#include "disk.h"
#include "battery.h"
#include "scan.h"
#include "config.h"
struct utsname u;
#include "hex2ansi.h"
struct stat st;

char *get_inf(char *path) {
  if (uname(&u) != 0) return "UName couldn't load";
  bool used[256];
  scan_tmpl_vars(path, DEFAULT_TMPL, used);


  char uptime_str[32] = "";
  if (used['u']) {
    long up = get_uptime();
    snprintf(uptime_str, sizeof(uptime_str), "%lluh %llum", UPTIME_HOURS(up), UPTIME_MINUTES(up));
  }

  char mem_str[32] = "";
  if (used['m']) {
    mem_info_t mem;
    get_mem_info(&mem);
    snprintf(mem_str, sizeof(mem_str), "%.2f GiB / %.2f GiB", mem.used_gb, mem.total_gb);
  }

  char disk_str[32] = "";
  if (used['d']) {
    disk_info_t dis;
    disk_info(&dis);
    snprintf(disk_str, sizeof(disk_str), "%.2f Gb / %.2f Gb", dis.used_gb, dis.total_gb);
  }
  const char* bat = "";
  if (used['B']) {
    bat = battery();
  } 
  const char* cpu = "";
  if (used['g']){
    cpu = get_cpu_info();
  }
  char* accent = cfg.accent;
  hex2ansi(cfg.accent, accent);
  char* seperator;
  const char *vars[256] = VARS_LIST;
  static char inf[2048];
  render_tmpl(inf, sizeof(inf), path, DEFAULT_TMPL, vars, cfg.format[0]);
  return inf;
}

char *fetch(char *p, char *file) {
 const char *logo[256] = COLOR_LIST;
 
int fd = open(file, O_RDONLY);
  size_t size = (fd >= 0 && fstat(fd, &st) == 0 && st.st_size > 0) ? (size_t)st.st_size : 0;

  if (size > MAX_LOGO_SIZE) {
    size = 0;
    if (fd >= 0) close(fd);
    fd = -1;
  }
  size_t out_cap = (size * 2) + 2048;
  char *output = malloc(out_cap); // fixed memory leak in output
  char *l = malloc(out_cap); // fixed memory issue here i didn't notice i been using a second useless variable for freeing
char *cur = l; // to hold the original address of malloc since i overwrite it sooo

if (!output || !l) {
  free(output);
  free(cur);
  if (fd >= 0) close(fd);
  return NULL;
}
  int width = 0;
  if (fd >= 0) {
    size_t n = read(fd, l, size);
    l[n] = '\0';
    close(fd);
    render(l, out_cap, logo);
    width = max_visual_width(l) + cfg.spacing; // yes this was painful it caused my entire family to burn down
  }
  size_t used = 0; // i count each char from here so it's O(n) not O(n^2) cus i used to lowkey strlen the entire string everytime i loop through a char
  output[used++] = '\n';

  while (l || p) {
    char *logo_line = l ? strsep(&l, "\n") : "";
    char *info_line = p ? strsep(&p, "\n") : "";
    
    
    if (!*logo_line && !*info_line && !l && !p) break;
    
        size_t logo_len = strlen(logo_line);                       
    size_t info_len = strlen(info_line);                       
    int pad = width - visual_width(logo_line);       

 //   size_t total = logo_len + (size_t)pad + info_len + 1;        
//    if (used + total >= out_cap) break;                     

    memcpy(output + used, logo_line, logo_len); used += logo_len;
    memset(output + used, ' ', (size_t)pad);     used += (size_t)pad;
    memcpy(output + used, info_line, info_len); used += info_len; 
    output[used++] = '\n';                                   
    // used += (size_t)snprintf(output + used, out_cap - used, "%s%*s%s\n", logo_line,
    // width - visual_width(logo_line), "", info_line);
  }
  output[used] = '\0';            
  free(cur);
  return output;
}
