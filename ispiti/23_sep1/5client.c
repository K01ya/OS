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

void *getMemoryBlock(char* path, int *size){

    int fd = shm_open(path, O_RDWR, 0);
    check_error(fd != -1, "shm_open");

    struct stat fInfo;
    check_error(fstat(fd, &fInfo) != -1, "stat");

    *size = fInfo.st_size;
    void *addr = mmap(0, *size, PROT_READ|PROT_WRITE , MAP_SHARED, fd, 0);
    check_error(addr != MAP_FAILED, "mmap");

    close(fd);
    return addr;
}

int main(int argc, char **argv){

    check_error(argc == 2, "argc");

    int size = 0;
    OsInputData* shmo = (OsInputData* )getMemoryBlock( argv[1], &size);
    check_error(sem_wait(&shmo->dataReady) != -1, "sew_wait");

    int n = strlen(shmo->array);
    int br = 0;
    for(int i = 0; i < n; i++){
        if(shmo->array[i] >= '0' && shmo->array[i] <= '9'){
            shmo->result[br] = shmo->array[i];
            br++;
        }
    }
    if(br == 0) shmo->resultSize = -1;
    else shmo->resultSize = br;

    check_error(sem_post(&shmo->operationDone) != -1,"sep_post");
    for(int i = 0; i < br; i++){
        printf("%d ", shmo->result[i]);
    }
    printf("%c\n", shmo->resultSize);

    check_error(munmap(shmo, sizeof(OsInputData)) != -1, "munmap");
    check_error(shm_unlink(argv[1]) != -1, "shm_unlink");

    exit(EXIT_SUCCESS);
}
