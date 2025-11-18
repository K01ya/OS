#define _XOPEN_SOURCE 700

#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <sys/stat.h>
#include <sys/types.h>
#include <pwd.h>
#include <grp.h>

#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

int main(int argc, char **argv){

    check_error(argc == 2, "args");

    struct stat fInfo;
    check_error(lstat(argv[1], &fInfo) != -1, "lstat");

    struct group *grupa = getgrgid(fInfo.st_gid);
    check_error(grupa != NULL, "getgrgid");

    struct passwd *user = getpwuid(fInfo.st_uid);
    check_error(user != NULL, "getpwuid");

    printf("%s %s\n", user->pw_name, grupa->gr_name);


    exit(EXIT_SUCCESS);
}
