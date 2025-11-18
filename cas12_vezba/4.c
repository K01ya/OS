#include<stdio.h>
#include<stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            fprintf(stderr, "%s\n", msg);\
            perror(msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

#define MAX_SIZE (8192)

int main(int argc, char** argv){
    check_error(argc==2, "argc");

    int par2ch[2];
    int ch2par[2];

    check_error(pipe(par2ch) != -1, "pipe");
    check_error(pipe(ch2par) != -1, "pipe");

    pid_t cpid = fork();
    check_error(cpid!= -1, "fork")

    if(cpid == 0){
        check_error(close(ch2par[0]) != -1, "close");
        check_error(close(par2ch[1]) != -1, "close");

        check_error(dup2(ch2par[1], STDOUT_FILENO) != -1, "dup2");
        check_error(dup2(par2ch[0], STDOIN_FILENO) != -1, "dup2");


        check_error(close(ch2par[1]) != -1, "close");
        check_error(close(par2ch[0]) != -1, "close");

        check_error(execlp("tr", "tr", "a", "A", NULL) != -1, "execlp");
    }

    else{
        check_error(close(ch2par[1]) != -1, "close");
        check_error(close(par2ch[0]) != -1, "close");

        int fd = open(argv[1], O_RDONLY);
        check_error(fd != -1, "open");

        int readB = 0;
        char* buffer = malloc(MAX_SIZE);
        check_error(buffer != NULL, "malloc");

        memset(buffer, 0, MAX_SIZE);

        check_error((readB = read(fd, buffer, MAX_SIZE)) != -1, "read");
        check_error(write(par2ch[1], buffer, MAX_SIZE) != -1, "write");

        check_error((readB = read(ch2par[0], buffer, MAX_SIZE)) != -1, "read");
        close(par2ch[1]);
        close(ch2par[0]);
        free(buffer);
    }

    int status;
    check_error(wait(&status) != NULL, "wait");
    if(WIFEXITED(status) && WEXITSTATUS(status) != EXIT_SUCCESS)
            return WEXITSTATUS(status);

    exit(EXIT_SUCCESS);
}
