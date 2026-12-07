#ifndef PATH_H
#define PATH_H
#include <string.h>
#include <unistd.h>
static inline char *filepath(char* file){
        static char path[256];
        ssize_t len = readlink("/proc/self/exe", path, sizeof(path) - 1);
        if (len == -1) return "Can't locate image";
        path[len] = '\0';
        char *slash = strrchr(path, '/');
        if (slash) strcpy(slash + 1, file);
        return path;
    }
#endif