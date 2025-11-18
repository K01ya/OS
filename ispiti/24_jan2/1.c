#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include<limits.h>
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <stdbool.h>
#include <utime.h>


#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

time_t max(const time_t a, const time_t b){
    return (a>b) ? a : b;
}

int main(int argc, char **argv){

    check_error(argc == 1, "argc");

    DIR *otvori = opendir(".");
    check_error(otvori != NULL, "opendir");

    time_t max_m = 0;
    time_t max_a = 0;

    errno = 0;
    struct dirent* tren;
    while(tren = readdir(otvori)){
        if(tren->d_type == DT_REG){
            struct stat fInfo;
            check_error(stat(tren->d_name, &fInfo) != -1, "stat");
            max_m = max(max_m, fInfo.st_mtime);
            max_a = max(max_m, fInfo.st_atime);
        }
    }
    if(errno != 0) check_error(false, "readdir");

    rewinddir(otvori);

    struct utimbuf newTime;
    newTime.actime = max_a;
    newTime.modtime = max_m;

    while(tren = readdir(otvori)){
        check_error(utime(tren->d_name, &newTime) == 0, "utime");
    }

    check_error(closedir(otvori) != -1, "closedir");

    exit(EXIT_SUCCESS);
}
