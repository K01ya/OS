#include<stdio.h>
#include<stdlib.h>
#include<errno.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            fprintf(stderr, "%s\n" ,msg);\
            perror(msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

int main(int argc, char **argv){

    check_error(argc == 4, "argc");

    int a = atoi(argv[2]);
    int b = atoi(argv[3]);

    struct stat fInfo;
    check_error(stat(argv[1], &fInfo) != -1, "stat");
    check_error(S_ISREG(fInfo.st_mode), "not reg file");

    int fd = open(argv[1], O_RDWR);
    check_error(fd != -1, "open");

    char* buffer = malloc(fInfo.st_size+1);
    check_error(buffer != NULL, "malloc");

    check_error(read(fd, buffer, fInfo.st_size) != -1, "read");
    int removed = b-a+1;
    for(int i = a; i <= b; i++){
        printf("%c", buffer[i]);
    }
    printf("\n%d\n", removed);

    /*  write(fd, buffer, a);                         // deo pre izbacivanja
        write(fd, buffer + b + 1, fInfo.st_size* - b); // deo posle izbacivanja
        ftruncate(fd, fInfo.st_size - removed);
     */
    memmove(buffer+a, buffer + b + 1, fInfo.st_size - b);
    check_error(ftruncate(fd,fInfo.st_size-removed)!=-1,"ftruncate");
    check_error(lseek(fd, 0, SEEK_SET) != -1, "lseek");
    check_error(write(fd, buffer, fInfo.st_size-removed) != -1, "write");
    free(buffer);
    close(fd);
    exit(EXIT_SUCCESS);
}
