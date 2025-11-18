#include<stdio.h>
#include<stdlib.h>
#include<error.h>

#include <fcntl.h>
#include <sys/stat.h>
#include <utime.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>

#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

void obrisi_sadzaj(const char* path){

    struct stat info;
    check_error(stat(path, &info) != -1, "stat");

    int fd = open(path, O_WRONLY | O_TRUNC);
    check_error(fd != -1, "open");
    close(fd);

    struct utimbuf Time;
    Time.actime = info.st_atime;
    Time.modtime = info.st_mtime;
    check_error(utime(path, &Time) != -1, "utime");

}

int main(int argc, char** argv){

    check_error(argc==2, "argc");

    obrisi_sadzaj(argv[1]);

    exit(EXIT_SUCCESS);
}
