#define _GNU_SOURCE

#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <sys/mman.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <semaphore.h>


#define MAX_ARRAY (1024)

#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

typedef struct{
    sem_t inDataReady;
    sem_t averageCalculated;
    float array[MAX_ARRAY];
    unsigned arrayLen;
    float average;
}konst;

int main(int argc, char **argv){

    check_error(argc == 2, "args");

    int fd = shm_open(argv[1], O_RDWR | O_CREAT, 0600);
    check_error(fd != -1, "open");

    check_error(ftruncate(fd, sizeof(konst)) != -1, "ftunc");

    konst *addr = mmap(0, sizeof(konst), PROT_READ | PROT_WRITE,  MAP_PRIVATE, fd, 0);
    check_error(addr != NULL, "mmap");

    check_error(sem_init(&addr->averageCalculated, 1, 1) != -1, "sem_init");
    check_error(sem_init(&addr->inDataReady, 1, 0) != -1, "sem_init");

    float number;
    addr->arrayLen = 0;
    while(scanf("%f",&number)!=EOF){
        addr->array[addr->arrayLen] = number;
        addr->arrayLen++;
    }

    check_error(sem_post(&addr->inDataReady) != -1, "sem_post");

    close(fd);
    check_error(munmap(addr, sizeof(konst)) != -1, "unmap");


    exit(EXIT_SUCCESS);
}
