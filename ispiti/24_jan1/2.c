#define _XOPEN_SOURCE 700


#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <ftw.h>
#include <sys/stat.h>
#include <limits.h>
#include <sys/types.h>
#include <pwd.h>



#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

int fun(const char *fpath, const struct stat *sb, int typeflag, struct FTW *ftwbuf){

    if((S_ISFIFO(sb->st_mode)) && (sb->st_mode & S_IRGRP) && (sb->st_mode & S_IWGRP)){
        char* rpath = realpath(fpath, NULL);
        check_error(rpath != NULL, "realpath");

        struct passwd *user = getpwuid(sb->st_uid);
        check_error(user != NULL, "user get");

        printf("%s: %s", rpath, user->pw_name);

        free(rpath);
    }


    return 0;
}


int main(int argc, char **argv){

    check_error(argc==2,"args");
    struct stat fileInfo;
    check_error(stat(argv[1],&fileInfo)!=-1,"stat");
    check_error(S_ISDIR(fileInfo.st_mode),"folder");

    check_error(nftw(argv[1], fun, 50, 0) != -1, "nftw");

    exit(EXIT_SUCCESS);
}
