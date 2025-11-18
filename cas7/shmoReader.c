#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <sys/mman.h>
#include <sys/stat.h>        /* For mode constants */
#include <fcntl.h>
#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

    void *osGetMemBlock(const char* path, unsigned* size){
        int memFd = shm_open(path, O_RDONLY, 0);

        struct stat fInfo;
        check_error(fstat(memFd, &fInfo) != -1, "fstat failed");
        *size = fInfo.st_size;
        void* addr;
        check_error((addr = mmap(0, *size, PROT_READ, MAP_SHARED, memFd, 0)) != MAP_FAILED, "mmap failed");

        close(memFd);
    }

int main(int argc, char **argv){

    check_error(argc == 2, "argc");

    unsigned size = 0;
    int *niz = osGetMemBlock(argv[1], &size);
    int brojEl = size/sizeof(int);

    int i = 0;
    for(i = 0; i < brojEl; i++){
        printf("%d ", niz[i]);
    }
    printf("\n");
    check_error(munmap(niz,size) != -1, "munmap");
    check_error(shm_unlink(argv[1]) != -1, "shm_unlink failed");

    exit(EXIT_SUCCESS);
}

