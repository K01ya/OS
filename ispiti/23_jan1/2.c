#define _XOPEN_SOURCE 700
#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <ftw.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>


#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

char* ext = NULL;
size_t vel = 0;

int fun(const char *fpath, const struct stat *sb, int typeflag, struct FTW *ftwbuf){

    if(typeflag == FTW_F){
        char* t_ext = strrchr(fpath + ftwbuf->base, '.');
        if( t_ext != NULL && (strcmp(t_ext, ext) == 0)){
            time_t now = time(NULL);
            check_error(now != -1, "time");

            if((now - sb->st_mtime)/(24*60*60) <= 7){
                vel+=sb->st_size;
            }
        }
    }

    return 0;
}

int main(int argc, char **argv){

    check_error(argc == 3, "argc");
    struct stat fInfo;
    check_error(stat(argv[1],&fInfo)!=-1,"stat");
    check_error(S_ISDIR(fInfo.st_mode),"folder");

    ext = argv[2];

    check_error(nftw(argv[1], fun, 50, 0) != -1, "nftw");

    printf("%ld\n", vel);

    exit(EXIT_SUCCESS);
}
