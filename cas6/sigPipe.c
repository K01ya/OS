#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE  (200809L)

#include<stdlib.h>
#include<stdio.h>
#include<errno.h>
#include <unistd.h>
#include<stdbool.h>
#include <signal.h>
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

bool sigint = false;
int write_end = -1;

void obradi(int signum){
    check_error(write(write_end, "kraj", 4) != -1, "write");
    sigint = true;
}

int main(int argc, char **argv){

    check_error(argc==1, "argc");

    int pipeFds[2];
    check_error(pipe(pipeFds) != -1, "pipe");

    write_end = pipeFds[1];

    pid_t pid = fork();
    check_error(pid != -1, "fork");

    if(pid > 0){
        check_error(close(pipeFds[0])!= -1, "close");
        check_error(signal(SIGINT, obradi) != SIG_ERR, "signal");
        char* line = NULL;
        size_t size = 0;

        while(!sigint){
            check_error(getline(&line, &size, stdin) != -1, "getline failed");
            check_error(strlen(line) < MAX_SIZE, "message is too long");
            check_error(write(pipeFds[1], line, strlen(line)) != -1, "write failed");
        }
        check_error(close(pipeFds[1])!= -1, "close");
        free(line);
    }

    else{
        check_error(close(pipeFds[1])!= -1, "close");
        char buf[MAX_SIZE];
        check_error(buf != NULL, "malloc");
        while(1){
            int readB = read(pipeFds[0], buf, MAX_SIZE);
            check_error(readB != -1, "read");
            buf[readB] = 0;
            printf("%s\n", buf);
            if(strcmp(buf, "kraj") == 0){
                printf("Kraj\n");
                break;
            }
        }
        check_error(close(pipeFds[0])!=-1, "close");
        exit(EXIT_SUCCESS);
    }
    check_error(wait(NULL) != -1, "wait");

    exit(EXIT_SUCCESS);
}
