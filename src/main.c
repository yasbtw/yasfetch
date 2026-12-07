#include <string.h>
#include <sys/utsname.h>
#include <unistd.h>
#include "logo.h"
#define PRINT(str) write(1, (str), strlen(str) - 1)

int main(int argc, char *argv[]) {

    if (argc > 1 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
        const char help_msg[] =
            "Usage: ./yasfetch \n"
            "\n"
            "Options:\n"
            "  -h, --help    Show this help message and exit\n";

        PRINT(help_msg);
        return 0;
    }
    

    char* output = fetch(get_inf(), "logo.txt");
    //write(1, output, strlen(output));
    PRINT(output);
    return 0;
}