
#include <sys/types.h> //sistemski tipovi
#include <sys/stat.h> //informacije o fajlu
#include <unistd.h> //spisak cesto koriscenih fja za pristup POSIX sistemskih poziva
#include <fcntl.h> //file control
#include <stdio.h>
#include <stdlib.h>
#include <ftw.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <errno.h>
#include <stdbool.h>
#include <limits.h>

#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            fprintf(stderr, "%s\n" ,msg);\
            perror(msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

#define check_pthread(err,msg)\
    do{\
        int _err = err;\
        if(_err>0){\
            errno = _err;\
            check_error(false, msg);\
        }\
    }while(0)

int n, m;
int** mat;
int GlobalMax = INT_MIN;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

typedef struct{
    int idx;
}Arg;

void* fun(void* args){
    Arg* input = (Arg*)args;

    int tren_max = INT_MIN;
    for(int i = 0; i < m; i++){
        if(mat[input->idx][i] > tren_max) tren_max = mat[input->idx][i];
    }
    check_pthread(pthread_mutex_lock(&mutex), "lock");
    if(tren_max > GlobalMax) GlobalMax = tren_max;
    check_pthread(pthread_mutex_unlock(&mutex), "unlock");

    return NULL;
}

int main(int argc, char **argv){
    check_error(argc == 2, "argc");

    FILE* f = fopen(argv[1], "r");
    check_error(f != NULL, "fopen");
    fscanf(f, "%d", &n);

    mat = malloc(n*sizeof(int*));
    check_error(mat != NULL, "malloc");
    for(int i = 0; i < n; i++){
        fscanf(f, "%d", &m);
        mat[i] = malloc(m*sizeof(int));
        check_error(mat[i] != NULL, "malloc mat[i]");

        for(int j = 0; j < m; j++)
            fscanf(f, "%d", &mat[i][j]);
    }

    pthread_t *tids = malloc(n*sizeof(pthread_t));
    check_error(tids != NULL, "malloc");

    Arg* data = malloc(n*sizeof(Arg));
    check_error(data != NULL, "malloc");

    for(int i = 0; i < n; i++){
        data[i].idx = i;
        check_pthread(pthread_create(&tids[i], NULL, fun, &data[i]), "create");
    }

    for(int i = 0; i < n; i++){
        check_pthread(pthread_join(tids[i], NULL), "join");
    }

    printf("%d\n", GlobalMax);

    check_pthread(pthread_mutex_destroy(&mutex),"destroy");
    free(data);
    free(tids);
    fclose(f);
    for(int i = 0; i < n; i++){
        free(mat[i]);
    }
    free(mat);

    exit(EXIT_SUCCESS);
}
