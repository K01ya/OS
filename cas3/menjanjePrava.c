#include<stdlib.h>
#include<stdio.h>
#include<error.h>

#define check_error(cnd,msg)
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

int main(int argc, char** argv){

    check_error(argc==3, "argc");

    int prava = strtol(argv[2], NULL, 8);
    check_error( prava != INT_MIN || prava != INT_MAX, "strtol");

    int fd = open(argv[1], O_CREAT, prava);
    check_error(fd != -1, "open");

    close(fd);

    check_error(chmod(argv[1], prava) != -1, "chmod");

    exit(EXIT_SUCCESS);
}
