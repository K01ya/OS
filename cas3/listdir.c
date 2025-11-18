#include<stdio.h>
#include<stdlib.h>
#include<errno.h>

#include<sys/types.h>
#include<dirent.h>
#include <string.h>


#define check_error(cond,userMsg)\
do {\
    if (!(cond)) {\
        perror(userMsg);\
        exit(EXIT_FAILURE); \
    }\
} while(0)

int main(int argc, char** argv){

    check_error(argc==1, "argc");

    DIR* dir_entry = opendir(".");
    check_error(dir_entry != NULL, "opendir");

    struct dirent *list_dir = NULL;
    errno = 0;
    while( (list_dir = readdir(dir_entry)) != NULL){
        if(strcmp(list_dir->d_name, ".") != 0 && strcmp(list_dir->d_name, "..") != 0){
            printf("%s\n", list_dir->d_name);
        }
        errno = 0;
    }

    check_error(errno == 0, "readdir");

    closedir(dir_entry);

    exit(EXIT_SUCCESS);
}
