#define _POSIX_C_SOURCE 200809L
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <errno.h>

#include <sys/wait.h>

#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

#define MAX_SIZE (1024)

int main(int argc, char **argv){

    check_error(argc == 1, "argc");

    int pipeFd[2];
    check_error(pipe(pipeFd) != -1, "pipe");

    pid_t Chpid = fork();
    check_error(Chpid != -1, "fork");

    if(Chpid > 0){
        check_error(close(pipeFd[1]) != -1, "close");

        FILE *f = fdopen(pipeFd[0], "r");
        check_error(f != NULL, "fopen");

        char* line = NULL;
        size_t lineLen = 0;
        int lineNum = 0;
        ssize_t n;
        while( (n = getline(&line, &lineLen, f)) >= 0){
            if(lineNum >= 1){

                long long size = 0;
                /* citamo sve do cetvrte reci u liniji koja predstavlja velicinu */
                sscanf(line, "%*s%*d%*s%*s%lld", &size);
                printf("%lld\n", size);
            }
            lineNum++;
        }
        free(line);
        fclose(f);
    }

    else{
        //child
        check_error(close(pipeFd[0]) != -1, "read");

        check_error(dup2(pipeFd[1], STDOUT_FILENO) != -1, "dup");

        check_error(execlp("ls", "ls", "-l", NULL) != -1, "execlp");
    }

    int status;
    check_error(waitpid(Chpid, &status, 0) != -1, "wait");

    exit(EXIT_SUCCESS);
}
