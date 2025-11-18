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


void* createShmo(char* path, int size){
    int shmFd = shm_open(path, O_RDWR, 0600);
    check_error(shmFd != -1, "shmopen");

    check_error(truncate(path, size) != -1, "trunc");

    void* addr = mmap(0, size, PROT_READ|PROT_WRITE, MAP_SHARED, shmFd, 0);
    check_error(addr != MAP_FAILED, "mmap");
    return addr;
}

int main(int argc, char **argv){

    check_error(argc == 2, "argc");

    OsInputData *addr = createShmo(argv[1], sizeof(OsInputData));
    check_error(sem_init(&(addr->dataReady), 1, 0) != -1, "sem_init");
    check_error(sem_init(&(addr->operationDone), 1, 0) != -1, "sem_init");

    scanf("%d", &addr->arraySize);
    for(int i = 0; i < addr->arraySize; i++){
        scanf("%d", &addr->array[i]);
    }

    check_error(sem_post(&(addr->dataReady)) != -1, "sem_post");

    check_error(munmap(addr, sizeof(OsInputData)) != -1, "munmap");
    exit(EXIT_SUCCESS);
}
