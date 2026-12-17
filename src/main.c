#include <string.h>
#include <sys/utsname.h>
#include <unistd.h>
#include "logo.h"
#include "path.h"
#include <stdio.h>
#include <stdlib.h>
#include "kitty.h"
#include "config.h"
//#include "hex2ansi.h"
#define PRINT(str) write(1, (str), strlen(str))



int main(int argc, char *argv[]) {
loadcfg( filepath("config/config.conf"));
    // reminder just make a config path var and find the two files like how i did in the arguement
 char* Logo_path = filepath(cfg.logo);
 char* Template_path = filepath(cfg.template);
   for (int i = 1; i < argc; i++) {
    if ((strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0)) {
        const char help_msg[] =
            "Usage: ./yasfetch \n"
            "\n"
            "Options:\n"
            "  -h, --help    Show this help message and exit\n"
            "  -v --version Show the version of yasfetch\n";

        PRINT(help_msg);
        return 0;
        }  else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--version") == 0) {
            static const char ver_msg[] = "yasfetch 1.0.5\n";
            PRINT(ver_msg);
            return 0;
        }else if (strcmp(argv[i], "-a") == 0 || strcmp(argv[i], "--a") == 0) {
         if (i + 1 < argc) {
        Logo_path = argv[++i];
    }   else {
       
        PRINT("Error: -a logo path\n");
        return 1;
    } 

}else if (strcmp(argv[i], "-c") == 0 || strcmp(argv[i], "--c") == 0) {
         if (i + 1 < argc) {
        Template_path = argv[++i];
    } else {
       
        PRINT("Error: -c template path\n");
        return 1;
    }

} else if (strcmp(argv[i], "-f") == 0 || strcmp(argv[i], "--f") == 0) {
         if (i + 1 < argc) {
            char* full_path = argv[++i];
                        snprintf(cfg.logo, sizeof(cfg.logo), "%s/%s",full_path,"logo.txt");
            snprintf(cfg.template, sizeof(cfg.template), "%s/%s",full_path,"template.txt");
            Template_path = cfg.template;
            Logo_path = cfg.logo;
          //  printf(" %s", cfg.logo);
           // snprintf(Logo_path, strlen(Logo_path), "%s/%s", full_path, "logo.txt");
         //   snprintf(Template_path, strlen(Template_path), "%s/%s", full_path, "template.txt");
    }   else {
       
        PRINT("Error: -f requires config folder path\n");
        return 1;
    } 

        }
    
     }
 //  printf("host=%s\ntheme=%s\npadding=%d logo=%s %s\n", cfg.template,cfg.logo, cfg.padding,Logo_path,Template_path);

    char* output = fetch(get_inf(Template_path), Logo_path);
   if (!output) return 1;
   
    PRINT(output);
  //    kitty_show_png_path("image.png");

    free(output); // forgive me for not adding this in the first place 
    return 0;
}
