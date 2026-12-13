#ifndef LOGO_H
#define LOGO_H
char *get_inf(char* path);
char* fetch(char* p, char* fil);

  #define MAX_LOGO_SIZE (1024 * 1024) // 1 MiB max



#define RESET "\033[0m"
#define RED "\033[1;31m"
#define COLOR "\033[1;37m"
#define ACCENT COLOR
#define CYAN "\033[36m"
#define BOLD "\033[1m"

#define VARS_LIST                                                              \
  {['n'] = getenv("USER") ?: "user",                                           \
   ['t'] = getenv("TERM") ?: "unknown",                                        \
   ['w'] = getenv("XDG_CURRENT_DESKTOP") ?: "tty",                             \
   ['s'] = cfg.seperator, \
   ['h'] = u.nodename,                                                         \
   ['k'] = u.release,                                                          \
   ['g'] = cpu,                                                     \
   ['u'] = uptime_str,                                                         \
   ['m'] = mem_str,                                                            \
   ['d'] = disk_str,                                                           \
   ['a'] = cfg.accent,                                                             \
   ['b'] = RED,                                                                \
   ['c'] = CYAN,                                                     \
   ['B'] = bat, \
   ['r'] = RESET}


#define DEFAULT_TMPL                                                                \
  "\n\n %a%n%r@%h\n %a⚙︎ Kernel%r: %k\n %a★ Terminal%r: %t\n %aλ WM%r: %w\n " \
  "%a⏱ Uptime%r: %u\n %a≡ Mem%r: %m\n "

#define COLOR_LIST \
{['a'] = ACCENT, \
['b'] = RED, \
['c'] = CYAN, \
['v'] = BOLD, \
['r'] = RESET} 

#endif