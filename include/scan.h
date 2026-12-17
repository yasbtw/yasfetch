#ifndef SCAN_H
#define SCAN_H

#include <string.h>
#include <stdio.h>
#include <stdbool.h>

static void scan_tmpl_vars(const char *path, const char *fallback, bool used[256]) {
  memset(used, 0, 256 * sizeof(bool));
  const char *tmpl = fallback;
  char buf[2048];

  if (path) {
    FILE *f = fopen(path, "r");
    if (f) {
      size_t n = fread(buf, 1, sizeof(buf) - 1, f);
      buf[n] = '\0';
      fclose(f);
      tmpl = buf;
    }
  }

  if (!tmpl) return;
  for (size_t i = 0; tmpl[i] && tmpl[i + 1]; i++) {
    if (tmpl[i] == '%') {  // change '%'if temp has diff prefix which is probably im gonna be choosing & i'm pretty unsure
      used[(unsigned char)tmpl[i + 1]] = true;
      i++;
    }
  }
}
#endif
