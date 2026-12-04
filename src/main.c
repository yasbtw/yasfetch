#include <string.h>
#include <sys/utsname.h>
#include <unistd.h>
#include "logo.h"
int main() {
    char* output = fetch(get_inf(), "logo.txt");
    write(1, output, strlen(output));
    return 0;
}