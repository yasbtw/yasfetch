#ifndef PATH_H
#define PATH_H
#include <string.h>
#include <unistd.h>

static inline char *filepath(char* file){
    static char paths[8][256]; // Holds up to 8 separate paths at once idk if i should keep them 8 or dyanmic or wtv ig
    static int idx = 0;
    char *path = paths[idx++ % 8];
        ssize_t len = readlink("/proc/self/exe", path, sizeof(paths[0]) - 1);
        if (len == -1) return "Can't locate image";
        path[len] = '\0';
        char *slash = strrchr(path, '/');
        if (slash) strcpy(slash + 1, file);
        return path;
    }



#endif