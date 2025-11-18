#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

int main(int argc, char **argv){

    check_error(argc == 2, "argc");



    exit(EXIT_SUCCESS);
}
