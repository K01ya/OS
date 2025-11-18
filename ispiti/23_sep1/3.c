#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <unistd.h>
#include <sys/wait.h>


#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

#define MAX (4096)

int main(int argc, char **argv){

    check_error(argc==1,"args");

    int ch2par[2];
    check_error(pipe(ch2par) != -1, "pipe");


    pid_t cpid = fork();
    check_error(cpid != -1, "fork");

    if(cpid == 0){
        //child
        check_error(close(ch2par[0]) != -1, "close");
        check_error(dup2(ch2par[1], STDOUT_FILENO) != -1,"dup2");

        check_error(execlp("pwd", "pwd", NULL) != -1, "execlp");
        exit(EXIT_SUCCESS);
    }

    check_error(wait(NULL) != -1,"wait");
    check_error(close(ch2par[1]) != -1, "close");

    int sum_B = 0;
    int readB = 0;
    char *buffer[MAX];

    while((readB = read(ch2par[0], buffer+sum_B, MAX-sum_B)) > 0){
        sum_B += readB;
    }
    buffer[sum_B] = '\0';
    printf("%d\n", sum_B-1);

    check_error(close(ch2par[0]) != -1, "close");

    exit(EXIT_SUCCESS);
}
