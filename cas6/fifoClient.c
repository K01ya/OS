#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_SIZE (1024)

#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

int main(int argc, char **argv){

    check_error(argc == 2, "argc");

    int fd = open(argv[1], O_WRONLY);
    check_error(fd != -1, "open");

    char buf[MAX_SIZE];
    do{
        int br = rand();
        sprintf(buf, "%d", br);
        int upisano = write(fd, buf, MAX_SIZE);
        check_error(upisano != -1, "write");
        scanf("%s", buf);
    }while(!strcasecmp("yes", buf));

    close(fd);

    exit(EXIT_SUCCESS);
}
