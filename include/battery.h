#ifndef BATTERY_H
#define BATTERY_H
#include <dirent.h>
#include <stdio.h>
#include <string.h>
static inline const char *battery(void) {
  DIR *dir = opendir("/sys/class/power_supply");
  if (dir == NULL) {
    perror("opendir failed");
    return "";
  }
  static char line[16];
  static char status[16];
  static char output[32];
  struct dirent *entry;
  while ((entry = readdir(dir)) != NULL) {
    if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
    char path[512];
    if (strncmp(entry->d_name, "BAT", 3) == 0) {
      snprintf(path, sizeof(path), "/sys/class/power_supply/%s/capacity", entry->d_name);
      FILE *fp = fopen(path, "r");
      if (fp) {
          if (fgets(line, sizeof(line), fp)) {
          line[strcspn(line, "\n")] = '\0';
        }
        fclose(fp);
      }
    snprintf(path, sizeof(path), "/sys/class/power_supply/%s/status", entry->d_name);
      fp = fopen(path, "r");
      if (fp) {
        fgets(status, sizeof(status), fp);
        snprintf(output, sizeof(output), "%s%% %s", line, status);
        
        fclose(fp);
          closedir(dir);
        return output;
      }
    }
  }

  closedir(dir);
  return "N/A";
}
#endif