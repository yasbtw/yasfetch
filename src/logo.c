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
  render_tmpl(inf, sizeof(inf), path, DEFAULT_TMPL, vars);
  return inf;
}

char *fetch(char *p, char *fil) { // I got ts so messy sorry been working on it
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
  char *output = malloc(out_cap); // fixed memory leak in output
  char *l = malloc(out_cap); // fixed memory issue here i didn't notice i been using a second useless variable for freeing
char *cur = l; // to hold the original address of malloc since i overwrite it sooo

if (!output || !l) {
  free(output);
  free(cur);
  if (file) fclose(file);
  return NULL;
}

  int width = 0;
  if (file) {
    size_t n = fread(logo_buf, 1, sizeof(logo_buf), file);
    logo_buf[n] = '\0';
    fclose(file);
    // in a fire that was caused by calculating visual width
    render(l, out_cap, logo_buf, logo);
    width = max_visual_width(l) + cfg.spacing; // yes this was painful it caused my entire family to burn down
  } // I FUCKING HATE CALCUJLATING WIDTHSIAOHOIASHDASHD)I   // char *l = logo_buf[0] ? logo_buf : NULL;

  size_t used = 0; // i count each char from here so it's O(n) not O(n^2) cus i used to lowkey strlen the entire string everytime i loop through a char
  output[used++] = '\n';

  while (l || p) {
    char *logo_line = l ? strsep(&l, "\n") : "";
    char *info_line = p ? strsep(&p, "\n") : "";
    if (!*logo_line && !*info_line && !l && !p) break;
    used += (size_t)snprintf(output + used, out_cap - used, "%s%*s%s\n", logo_line,
    width - visual_width(logo_line), "", info_line);
  }
  
  free(cur);
  return output;
}
