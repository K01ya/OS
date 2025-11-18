#define _XOPEN_SOURCE 700

#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

#define MAX_SIZE (1024)

int count_lines_in_file(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return -1;                // detetu dozvolimo da preskoči fajl uz -1
    char *line = NULL;
    size_t cap = 0;
    int cnt = 0;
    while (getline(&line, &cap, f) != -1) cnt++;
    free(line);
    fclose(f);
    return cnt;
}

int main(int argc, char **argv){

    check_error(argc == 1, "argv");

    int par2ch[2];
    int ch2par[2];

    check_error(pipe(par2ch) != -1, "pipe");
    check_error(pipe(ch2par) != -1, "pipe");

    pid_t cpid = fork();
    check_error(cpid != -1, "fork");

    if(cpid > 0){
        //par
        check_error(close(par2ch[0]) != -1," close");
        check_error(close(ch2par[1]) != -1," close");

        check_error(dup2(par2ch[1], STDOUT_FILENO) != -1, "dup2");

        char* path = malloc(MAX_SIZE);
        check_error(path != NULL, "malloc");

        while(scanf("%s", path) == 1){
            printf("%s", path);
        }

        check_error(wait(NULL) != -1, "wait");

        int n;
        int sum = 0;
        while(scanf("%d", &n) != EOF){
            sum += n;
        }

        check_error(dup2(STDOUT_FILENO, par2ch[1]) != -1, "dup2");
        printf("%d\n", sum);

        free(path);
        check_error(close(par2ch[1]) != -1," close");
        check_error(close(ch2par[0]) != -1," close");
    }

    else{
        //child
        check_error(close(par2ch[1]) != -1," close");
        check_error(close(ch2par[0]) != -1," close");

        FILE* in = fdopen(par2ch[0], "r");
        FILE* out = fdopen(ch2par[1], "w");

        check_error(in!=NULL, "fdopen");
        check_error(out!=NULL, "fdopen");

        char *path = NULL;
        size_t cap = 0;

        while(getline(&path, &cap, in) != -1){
            size_t len =strlen(path);
            if (len && path[len-1] == '\n') path[len-1] = '\0';

            int lines = count_lines_in_file(path);
            if (lines < 0) lines = 0;           // ili: tretiraj grešku kako želiš
            fprintf(out, "%d\n", lines);
            fflush(out);

        }

        check_error(dup2(ch2par[1], STDOUT_FILENO) != -1, "dup2");
        printf("%d\n", br);

        free(path);
        fclose(in);
        fclose(out);

        check_error(close(par2ch[0]) != -1," close");
        check_error(close(ch2par[1]) != -1," close");

        exit(EXIT_SUCCESS);
    }
    exit(EXIT_SUCCESS);
}
