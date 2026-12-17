#ifndef BATTERY_H
#define BATTERY_H
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
static inline const char *battery(void) {
  DIR *dir = opendir("/sys/class/power_supply");
  if (dir == NULL) {
    perror("opendir failed");
    return "N/A";
  }
  static char line[16];
  static char status[16];
  static char output[32];
  struct dirent *entry;
  while ((entry = readdir(dir)) != NULL) {
    if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
    if (strncmp(entry->d_name, "BAT", 3) == 0) {

      int fd, bat = openat(dirfd(dir), entry->d_name, O_RDONLY | O_DIRECTORY);
      ssize_t n;
      if (bat >= 0) {
        if ((fd = openat(bat, "capacity", O_RDONLY)) >= 0) {
          n = read(fd, line, sizeof(line) - 1);
          close(fd);
          line[n > 0 ? n - (line[n - 1] == '\n') : 0] = '\0';
        }
        if ((fd = openat(bat, "status", O_RDONLY)) >= 0) {
          n = read(fd, status, sizeof(status) - 1);
          close(fd);
          status[n > 0 ? n - (status[n - 1] == '\n') : 0] = '\0';
        }
        close(bat);
      }
      snprintf(output, sizeof(output), "%s%% %s", line, status);
      closedir(dir);
      return output;
    }
  }

  closedir(dir);
  return "N/A";
}
#endif
