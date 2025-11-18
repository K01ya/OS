#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <sys/stat.h>
#include <string.h>


#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

time_t max_time = 0;
static char last_symlink[PATH_MAX] = {0};

int fun(const char *fpath, const struct stat *sb, int typeflag, struct FTW *ftwbuf){

    if(typeflag == FTW_SL) {
        // Dobijamo lstat, jer stat dereferencira symlink
        struct stat linkStat;
        check_error(lstat(fpath, &linkStat) != -1, "lstat");

        // Upoređujemo vreme modifikacije
        if(linkStat.st_mtime > max_time) {
            max_time = linkStat.st_mtime;
            strncpy(last_symlink, fpath, PATH_MAX-1);
        }
    }
    return 0;
}

int main(int argc, char **argv){

    check_error(argc == 2, "argv");

    check_error(nftw(argv[1], fun, 50, 0) != -1, "nftw");

    if(strlen(last_symlink) == 0)
        printf("neuspeh\n");
    else
        printf("%s\n", last_symlink);

    exit(EXIT_SUCCESS);
}
