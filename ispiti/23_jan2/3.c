#include<stdlib.h>
#include<stdio.h>
#include<errno.h>
#include<limits.h>
#include <pthread.h>
#include <stdbool.h>


#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

#define check_pthread(perr, msg)\
    do{\
        int _err = perr;\
        if(_err > 0){\
            errno = _err;\
            check_error(false, msg);\
        }\
    }while(0)

int n = 0;
int m = 0;
int **mat;
int GlobalMax = 0;
int max_i = -1;
int max_j = -1;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

typedef struct{
    int idx;
}Input;

typedef struct{
    int max;
}Output;

void *fun(void *arg){
    Input* input = (Input *)arg;

    int i = input->idx;
    int max = INT_MIN;
    int maxj = -1;
    for(int j = 0; j < n; j++){
        if(mat[i][j] > max) {
            max = mat[i][j];
            maxj = j;
        }
    }

    check_pthread(pthread_mutex_lock(&mutex), "lock");
    if(max > GlobalMax){
        GlobalMax = max;
        max_i = i;
        max_j = maxj;
    }
    check_pthread(pthread_mutex_unlock(&mutex), "unlock");

    Output* retVal = malloc(sizeof(Output));
    check_error(retVal != NULL, "malloc");
    retVal->max = max;

    return retVal;
}

int main(int argc, char **argv){

    check_error(argc == 1, "argc");

    scanf("%d %d", &m, &n);

    check_pthread(pthread_mutex_init(&mutex, 0), "inti");

    mat = malloc(sizeof(int*) * m);
    check_error(mat != NULL, "malloc");

    for(int i = 0; i < m; i++){
        mat[i] = malloc(sizeof(int) *n);
        check_error(mat[i] != NULL, "malloc");
        for(int j = 0; j < n; j++){
            scanf("%d", &mat[i][j]);
        }
    }

    pthread_t *tids = malloc(sizeof(pthread_t) * m);
    check_error(tids != NULL, "malloc");

    Input* arg = malloc(sizeof(Input) * m);
    check_error(arg != NULL, "malloc");

    for(int i = 0; i < m; i++){
        arg[i].idx = i;
        check_pthread(pthread_create(&tids[i], 0, fun, &arg[i]), "create");
    }

    for(int i = 0; i < m; i++){
        Input* retVal = NULL;
        check_pthread(pthread_join(tids[i], (void**)&retVal), "join");
    }


    printf("%d %d %d", GlobalMax, max_i, max_j);

    check_pthread(pthread_mutex_destroy(&mutex), "destoy");
    free(tids);
    free(arg);
    for(int i = 0; i < m; i++)
        free(mat[i]);
    free(mat);

    exit(EXIT_SUCCESS);
}
