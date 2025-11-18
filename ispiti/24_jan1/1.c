#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <sys/stat.h>
#include<limits.h>

#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

int main(int argc, char **argv){

    check_error(argc > 1, "argc");

    int max_i = -1;
    long long max_size = INT_MIN;

    for(int i = 1; i < argc; i++){
        struct stat fInfo;
        check_error(stat(argv[i], &fInfo) != -1,"stat");

        if(fInfo.st_size > max_size){
            max_i = i;
            max_size = fInfo.st_size;
        }
    }

    printf("%s\n", argv[max_i]);

    exit(EXIT_SUCCESS);
}
