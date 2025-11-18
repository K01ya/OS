#include<stdio.h>
#include<stdlib.h>
#include<error.h>

#include <unistd.h>
#include <fcntl.h>
#include <string.h>


#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

void upisi(const char* path, const char* str){

    //mode_t mode = (S_IRWXU || S_IRWXG || S_IRWXO);
    mode_t mode = 0644;
    
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, mode);
    check_error(fd != -1, "open");

    int br_bajtova = strlen(str);
    int upisano = write(fd, str, br_bajtova);
    check_error(upisano == br_bajtova, "write");

    close(fd);
}

int main(int argc, char** argv){

    check_error(argc==3, "argc");
    upisi(argv[1], argv[2]);

    exit(EXIT_SUCCESS);
}
