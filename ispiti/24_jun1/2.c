#define _XOPEN_SOURCE 500
#include <sys/types.h> //sistemski tipovi
#include <sys/stat.h> //informacije o fajlu
#include <unistd.h> //spisak cesto koriscenih fja za pristup POSIX sistemskih poziva
#include <fcntl.h> //file control
#include <stdio.h>
#include <stdlib.h>
#include <ftw.h>
#include <string.h>
#include <time.h>
#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            fprintf(stderr, "%s\n" ,msg);\
            perror(msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

int sum = 0;
char* ext = NULL;

int obradi(const char *fpath, const struct stat *sb, int typeflag, struct FTW *ftwbuf){
    char* exxt = strrchr(fpath + (ftwbuf->base), '.');
    if(exxt != NULL && (strcmp(exxt, ext) == 0) && S_ISREG(sb->st_mode)){
        time_t now = time(NULL);
        check_error(now != -1, "time");
        int timeDif = (now - sb->st_mtime)/(60*60*24);
        if(timeDif <= 7)
            sum += sb->st_size;
    }


    return 0;
}

int main(int argc, char **argv){

    check_error(argc == 3, "argc");

    ext = argv[2];

    check_error(nftw(argv[1], obradi, 50, 0) != -1, "nftw");

    printf("%d\n", sum);
    exit(EXIT_SUCCESS);
}
