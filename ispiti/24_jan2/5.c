#define _GNU_SOURCE

#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <sys/mman.h>
#include <sys/types.h>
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

    int fd = shm_open(argv[1], O_RDWR, 0);
    check_error(fd != -1, "open");

    struct stat fInfo;
    check_error(fstat(argv[1], &fInfo) != 01, "stat");
    int size = fInfo.st_size;

    konst *adr = mmap(NULL, size , PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    check_error(adr != MAP_FAILED, "mmap");

    check_error(sem_wait(&adr->inDataReady) != -1, "sem_wait");
    float sum = 0;
    for(int i = 0; i < adr->arrayLen; i++){
        sum += adr->array[i];
    }
    sum/=adr->arrayLen;
    adr->average = sum;

    check_error(sem_post(&adr->averageCalculated) != -1, "sem_post");

    printf("%f\n", adr->average);

    close(fd);
    check_error(munmap(adr, sizeof(konst)) != -1, "unmap");
    exit(EXIT_SUCCESS);
}
