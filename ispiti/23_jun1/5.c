#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE = 200809L

#include<stdio.h>
#include<stdlib.h>
#include<errno.h>

#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>


#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            fprintf(stderr, "%s\n", msg);\
            perror(msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

#define MAX_SIZE (255)

int main(int argc, char ** argv){

    check_error(argc == 3, "args");

    FILE* read = fopen(argv[1], "r+");
    check_error(read != NULL, "fopen");

    FILE* write = fopen(argv[2], "w");
    check_error(write!= NULL, "fopen");

    char* line = NULL;
    int len = 0;

    int fd = open(argv[1], O_RDWR);
    check_error(fd != -1, "open");
    int num = 0;

    while(getline(&line, &len, read) > 0 ){
        struct flock lock;
        lock.l_type = F_RDLCK;
        lock.l_whence = SEEK_SET;
        lock.l_start = ftell(read);
        lock.l_len = -strlen(line);

        check_error(fcntl(fd, F_GETLK, &lock) != -1, "fcntl");
        if(lock.l_type == K_UNLCK){
            fprintf(write, "%s", line);
            num++;
        }

    }

    free(line);
    close(fd);
    fclose(write);

    exit(EXIT_SUCCESS);
}
