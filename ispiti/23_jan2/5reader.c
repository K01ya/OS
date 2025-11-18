#define _XOPEN_SOURCE 700
#define _POSIX_C_SOURCE 200809L

#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <sys/mman.h>
#include <sys/stat.h>        /* For mode constants */
#include <fcntl.h>
#include <unistd.h>
#include <fcntl.h>
#include <semaphore.h>


#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

#define MAX_SIZE (1024)

typedef struct{
    sem_t dataReady;
    sem_t operationDone;
    int array[MAX_SIZE];
    int arraySize;
    int result[MAX_SIZE];
}OsInputData;

void* getShmo(char* path, int *size){
    int shmFd = shm_open(path, O_RDWR, 0);
    check_error(shmFd != -1, "shmopen");

    struct stat fInfo;
    check_error(fstat(shmFd, &fInfo) != -1, "fstat");
    *size = fInfo.st_size;

    void* addr = mmap(0, *size, PROT_READ|PROT_WRITE, MAP_SHARED, shmFd,0);
    check_error(addr != MAP_FAILED, "mmap");

    close(fd);

    return addr;
}

int main(int argc, char **argv){

    check_error(argc == 2, "argc");

    int size = 0;
    OsInputData* addr = (OsInputData*) getShmo(argv[1], &size);

    int novi_s = 0;
    check_error(sem_wait(&(addr->dataReady)) != -1, "sem_wait");
    for(int i = 0; i < addr->arraySize; i++){
        if(addr->array[i] % 2 == 0){
            addr->result[novi_s] = addr->array[i];
            novi_s++;
        }
    }
    if(novi_s == 0) novi_s = -1;

    addr->arraySize = novi_s;
    check_error(sem_post(&(addr->operationDone)) != -1, "sem_post");

    printf("%d\n", addr->arraySize);

    check_error(munmap(addr, size) != -1, "munmap");
    check_error(shm_unlink(argv[1]) != -1, "unlink");

    exit(EXIT_SUCCESS);
}
