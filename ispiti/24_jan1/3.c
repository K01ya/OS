#define _XOPEN_SOURCE 700


#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <ftw.h>
#include <sys/stat.h>
#include <limits.h>
#include <sys/types.h>
#include <pwd.h>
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

#define MAX_SIZE (256)

int main(int argc, char **argv){

    check_error(argc == 1, "argc");

    char* naziv = malloc(MAX_SIZE);
    check_error(naziv != NULL, "malloc");

    scanf("%s", naziv);
    strcat(naziv, ".dir");

    int pipeFd[2];
    check_error(pipe(pipeFd) != -1, "pipe");

    int cpid = fork();
    check_error(cpid != -1, "fork");

    if(cpid == 0){
        //child
        check_error(close(pipeFd[1])!= -1, "close");

        char* buffer = malloc(MAX_SIZE+1);
        int readB = read(pipeFd[0], buffer, MAX_SIZE);
        check_error(readB != -1, "read");

        buffer[readB] = '\0';

        mode_t prava = 0777;
        mode_t oldmask = umask(0);

        check_error(mkdir(buffer, prava) != -1, "mkdir");

        umask(oldmask);


        check_error(close(pipeFd[0])!= -1, "close");
        exit(EXIT_SUCCESS);
    }

    else{

        check_error(close(pipeFd[0])!= -1, "close");

        check_error(write(pipeFd[1], naziv, strlen(naziv)+1) != -1, "write");

        check_error(close(pipeFd[1])!= -1, "close");

        int status;
        check_error(wait(&status) != -1, "wait");

        if(!(WIFEXITED(status) && WEXITSTATUS(status) == EXIT_SUCCESS))
            return WEXITSTATUS(status);
    }


    exit(EXIT_SUCCESS);
}
