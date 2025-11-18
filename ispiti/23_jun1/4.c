#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE = 200809L

#include<stdio.h>
#include<stdlib.h>
#include<errno.h>

#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <signal.h>
#include <stdbool.h>
#include <time.h>


#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            fprintf(stderr, "%s\n", msg);\
            perror(msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

#define MAX_SIZE (1024)

bool terminate = false;
int action = 0;

void sigHandler(int sig){
    switch (sig){
        case SIGUSR1:
            action = 1;
            break;
        case SIGUSR2:
            action = 2;
            break;
        case SIGQUIT:
            terminate = true;
            break;
    }
}

void sizeFile(const char* name){

    struct stat fInfo;
    check_error(stat(name, &fInfo) != -1, "stat");

    printf("%ld\n", fInfo.st_size);
}

void lastFileMod(const char* name){

    struct stat fInfo;
    check_error(stat(name, &fInfo) != -1, "stat");

    struct tm *vreme = localtime(&(fInfo.st_mtim));
    printf("%d\n", vreme->tm_mon + 1);
}

int main(int argc, char ** argv){

    check_error(argc == 1, "args");

    char* path;

    while(1){

        check_error(signal(SIGUSR1, sigHandler) != SIG_ERR, "signal");
        check_error(signal(SIGUSR2, sigHandler) != SIG_ERR, "signal");
        check_error(signal(SIGQUIT, sigHandler) != SIG_ERR, "signal");
        pause();

        scanf("%ms", &path);

        if(terminate) break;
        switch (action){
            case 1:
                sizeFile(path);
                action = 0;
                break;
            case 2:
                lastFileMod(path);
                action = 0;
                break;
        }
    }
    free(path);

    exit(EXIT_SUCCESS);
}
