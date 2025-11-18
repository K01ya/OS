#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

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

int GlobalSum = 0;
pthread_mutex_t mutex= PTHREAD_MUTEX_INITIALIZER;

typedef struct{
    int br;
    int idx;
}Input;

typedef struct{
    int sum;
}Out;

void fun(void* argum){

    Input* ar = (Input*) argum;

    int x = ar->br;
    int zbir_cif = 0;
    int cifra = 0;

    while(x > 0){
        cifra = x % 10;
        zbir_cif += cifra;
        x /= 10;
    }

    check_pthread(pthread_mutex_lock(&mutex), "mutex_lock");
    GlobalSum += zbir_cif;
    check_pthread(pthread_mutex_unlock(&mutex), "mutex_lock");

    Out *output = malloc(sizeof(Out));
    check_error(output != NULL, "malloc");
    output->sum = zbir_cif;

    return output;
}

int main(int argc, char **argv){

    check_error(argc == 1, "argc");

    int n;
    scanf("%d", &n);

    pthread_t *tids = malloc(sizeof(pthread_t) * n);
    check_error(tids != NULL, "malloc");

    Input* argum = malloc(n*sizeof(Input));
    check_error(argum != NULL, "malloc");

    for(int i = 0; i < n; i++){
        int x;
        scanf("%d", &x);
        argum[i].br = x;
        argum[i].idx = i;

        check_pthread(pthread_create(&tids[i], 0, fun, &argum[i]), "pthread_create");
    }

    for(int i = 0; i < n; i++){
        Out* retVal = NULL;
        check_pthread(pthread_join(tids[i], (void**)&retVal), "pthread_join");
        free(retVal);
    }

    printf("%d\n", GlobalSum);
    free(tids);
    free(argum);
    check_pthread(pthread_mutex_destroy(&mutex), "mutex_lock");

    exit(EXIT_SUCCESS);
}
