#include<stdio.h>
#include<stdlib.h>
#include<errno.h>

#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>


#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            fprintf(stderr, "%s\n", msg);\
            perror(msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

int main(int argc, char ** argv){

    check_error(argc == 4,"args");

    int a = atoi(argv[2]);
    int b = atoi(argv[3]);

    int fd = open(argv[1], O_RDONLY);
    check_error(fd != -1, "open");

    check_error(lseek(fd, a, SEEK_SET) != -1, "lseek");

    char* name = malloc(sizeof(char) * b);
    check_error(name != NULL, "malloc");

    int readB = read(fd, name, b);
    check_error(readB != -1, "read");

    mode_t old_mask = umask(0);
    check_error(mkdir(name, 0777) != -1, "mkdir");
    umask(old_mask);

    printf("%s\n", name);

    free(name);
    check_error(close(fd) != -1, "close");

    exit(EXIT_SUCCESS);
}
