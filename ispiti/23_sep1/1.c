#define _XOPEN_SOURCE 700

#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <ftw.h>
#include <string.h>


#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

int fun(const char *fpath, const struct stat *sb, int typeflag, struct FTW *ftwbuf){

    char* ext = strrchr(fpath, '.');
    if((ext != NULL) && (strcmp(ext, ".git")==0)){
        printf("%s\n", fpath);
    }

    return 0;
}

int main(int argc, char **argv){

    check_error(argc == 2, "args");

    check_error(nftw(argv[1], fun, 50, 0) != -1, "nftw");

    exit(EXIT_SUCCESS);
}
