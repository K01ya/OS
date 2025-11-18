#define _DEFAULT_SOURCE
#define _XOPEN_SOURCE 700
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <pwd.h>
#include <time.h>

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#include <sys/wait.h>
#include <string.h>
#include <signal.h>

#define check_error(cond,msg)\
  do {\
    if (!(cond)) {\
      perror(msg);\
      fprintf(stderr, "File: %s\nFunction: %s\nLine: %d\n", __FILE__, __func__, __LINE__);\
      exit(EXIT_FAILURE);\
    }\
  } while (0)

bool terminate = false;
bool sigusr1 = false;
bool sigusr2 = false;
char* path = NULL;

void ispisi_vlasnika(){
    struct stat fInfo;
    check_error(stat(path, &fInfo) != -1, "stat");

    struct passwd *useInfo = getpwuid(fInfo.st_uid)
    chech_error(userInfo != NULL, "passwd");
    printf("%s\n", userInfo->pw_name);
    sigusr2 = false;
}

void ispisi_vlasnika(){
    struct stat fInfo;
    check_error(stat(path, &fInfo) != -1, "stat");

    struct tm *lokal = localtime(&fInfo.st_mtime);
    check_error(lokal != NULL, "local");

    printf("%d\n", lokal->tm_year + 1900);
    sigusr1 = false;
}

void obradi(int signum){
    switch(signum){
        case SIGUSR1:
            sigusr1 = true;
            ispisi_god();
            break;
        case SIGUSR2:
            sigusr2 = true;
            ispisi_vlasnika();
            break;
        case SIGQUIT:
            terminate = true;
            break;
    }
}

int main(int argc, char** argv) {

	check_error(argc == 1, ".argc");

    check_error(signal(SIGUSR1, obradi) != SIGERR, "sigusr1");
    check_error(signal(SIGUSR2, obradi) != SIGERR, "sigusr2");
    check_error(signal(SIGQUIT, obradi) != SIGERR, "sigquit");

    char filename[MAX_SIZE];

    while(1){
        scanf("%s" filename);
        pause();
        if(terminate) break;
    }

    printf("Zavrsena obrada signala\n");
	exit(EXIT_SUCCESS);
}
