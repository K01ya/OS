#define _POSIX_C_SOURCE 200809L

#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <sys/stat.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <semaphore.h>
#include <unistd.h>
#include <string.h>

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
    char array[MAX_SIZE];
    int resultSize;
    char result[MAX_SIZE];
}OsInputData;

void *createMemoryBlock(char* path, size_t size){

    int fd = shm_open(path, O_RDWR | O_CREAT, 0600);
    check_error(fd != -1, "open");

    check_error(ftruncate(fd, size) != -1,"ftruncate");

    void *addr = mmap(0, size, PROT_READ|PROT_WRITE , MAP_SHARED, fd, 0);
    check_error(addr!=MAP_FAILED, "mmap");
    close(fd);

    return addr;
}

int main(int argc, char **argv){

    check_error(argc == 2, "argc");

    size_t size = sizeof(OsInputData);
    OsInputData* shmo = (OsInputData* )createMemoryBlock(argv[1], size);

    check_error(sem_init(&shmo->dataReady, 1, 0) != -1, "sew_wait");
    check_error(sem_init(&shmo->operationDone, 1, 0) != -1, "sew_wait");

    scanf("%s", shmo->array);


    check_error(sem_post(&shmo->dataReady) != -1,"sep_post");
    check_error(munmap(shmo, size) != -1, "munmap");

    exit(EXIT_SUCCESS);
}
