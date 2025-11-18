#define _XOPEN_SOURCE 700
#include<stdlib.h>
#include<stdio.h>
#include<errno.h>
#include<pthread.h>
#include<string.h>
#include <stdbool.h>


#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

#define check_pthread(pthread_error, mesg)\
    do{\
        int _pthread_err = pthread_error;\
        if(_pthread_err > 0){\
            errno = _pthread_err;\
            check_error(false, "mesg");\
        }\
    }while(0)

typedef struct{
    char* file_name;
    int index;
}ArgType;

typedef struct{
    long sum;
    int index;
}ReturnType;

static long global_sum = 0;
static pthread_mutex_t global_lock = PTHREAD_MUTEX_INITIALIZER;

void* pthreadFun(void* arg){

    ArgType* args = (ArgType*) arg;

    FILE* f = fopen(args->file_name, "r");
    check_error(f != NULL, "fopen");
    char c;
    long local = 0;
    while(c = fgetc(f) != EOF){
            if(c == '+')
                local++;
            else if(c=='-')
                local--;
            else continue;
    }
    check_error(ferror(f) == 0, "read error");

    check_pthread(pthread_mutex_lock(&global_lock), "mutex_lock");
    global_sum += local;
    check_pthread(pthread_mutex_unlock(&global_lock), "mutex_lock");

    ReturnType* ret = malloc(sizeof(ReturnType));
    check_error(ret != NULL, "malloc");
    ret->index = args->index;
    ret->sum = local;

    fclose(f);

    return (void*)ret;
}

int main(int argc, char **argv){
    check_error(argc>=2, "argc");

    int num = argc-1;
    pthread_t* tids = malloc(num*sizeof(pthread_t));
    check_error(tids != NULL, "malloc");

    ArgType* arg = malloc(num * sizeof(ArgType));
    check_error(arg != NULL, "malloc");

    for(int i = 0; i < num; i++){
        arg[i].file_name = argv[i+1];
        arg[i].index = i;
        check_pthread(pthread_create(&tids[i], NULL, pthreadFun,(void *)&arg[i]), "create");
    }

    ReturnType* retVal = NULL;

    for(int i = 0; i < num; i++){

        check_pthread(pthread_join(tids[i],(void**)&retVal), "join");
        printf("%d,%ld\n", retVal->index, retVal->sum);
        free(retVal);
    }
    printf("%ld\n", global_sum);
    free(tids);
    free(arg);
    check_error(pthread_mutex_destroy(&global_lock), "mutex_destroy");
    exit(EXIT_SUCCESS);
}
