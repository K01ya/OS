#include<stdio.h>
#include<stdlib.h>
#include<errno.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)


int main(int argc, char** argv){

    check_error(argc == 2, "argc");

    pid_t pid = fork();
    check_error(pid != -1, "fork");

    if(pid == 0){
        char* last_slash = strrchr(argv[1], '/');
        char* program_name = NULL;
        if(last_slash == NULL)
            program_name = argv[1];
        else
            program_name = last_slash+1;

        check_error(execl(argv[1], program_name, "123", NULL) != -1, "execl");
    }

    int status;
    check_error(wait(&status) != -1, "wait");
    if(WIFEXITED(status)){
        int exit_code = WEXITSTATUS(status);
        if(exit_code == 0)
            printf("Child finished normally\n");
        else
            printf("Error");
    }else
        printf("Child finished abnormaly");

    exit(EXIT_SUCCESS);
}
