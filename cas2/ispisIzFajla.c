#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <errno.h>

#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

#define MAX_SIZE 1024

void ispisi_fajl(const char* path){

    int fd = open(path, O_RDONLY);
    check_error(fd > 0, "fdopen");

    char* buffer = malloc(MAX_SIZE);
    check_error(buffer != NULL, "malloc");

    int procitano;
    while(procitano = read(fd, buffer, MAX_SIZE)){
        check_error(read>0, "read");
        check_error(write(STDOUT_FILENO, buffer, procitano)>0, "write");
    }

    free(buffer);
    close(fd);
}

int main(int argc, char ** argv){

    check_error(argc==2, "argc");
    ispisi_fajl(argv[1]);

    exit(EXIT_SUCCESS);
}
