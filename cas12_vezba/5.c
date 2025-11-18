#define _DEFAULT_SOURCE_

#include<stdlib.h>
#include<stdio.h>
#include<errno.h>
#include <signal.h>
#include<stdbool.h>

#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

int vr = 0;
bool sigquit = false;

static int x;

void sighand(int sig){
    switch(sig){
        case SIGUSR1:
            vr = 1;
            break;
        case SIGUSR2:
            vr = 2;
            break;
        case SIGINT:
            vr = 3;
            break;
        case SIGQUIT:
            sigquit = true;
            break;
    }
}

int obrnut(int x){
    int rez = 0;
    while(x>0){
        rez = rez*10 + x%10;
        x /=10;
    }
    return rez;
}

int main(int argc, char **argv){

    check_error(signal(SIGUSR1, sighand) != SIG_ERR, "signal");
    check_error(signal(SIGUSR2, sighand) != SIG_ERR, "signal");
    check_error(signal(SIGINT, sighand) != SIG_ERR, "signal");
    check_error(signal(SIGQUIT, sighand) != SIG_ERR, "signal");

    check_error(argc==1, "argc");
    do{
        scanf("%s", &x);
        pause();
        switch (vr) {
            case 1:
                printf("%u\n", x*x);
                break;
            case 2:
                printf("%u\n", x*x*x);
                break;
            case 3:
                printf("%u\n", obrnut(x));
                break;
        }
        vr = 0;
    }while(!sigquit);

    exit(EXIT_SUCCESS);
}
