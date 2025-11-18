#define _POSIX_C_SOURCE 2
#define _XOPEN_SOURCE 700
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

#define MAX_SIZE (256)

int main(int argc, char **argv){
    check_error(argc == 2, "argc");

    int fd = open(argv[1], O_RDWR);
    check_error(fd != -1, "open");

    FILE* f = fdopen(fd, "r+");
    check_error(f != NULL, "fdopen");

    char *buffer = malloc(MAX_SIZE);
    check_error(buffer != NULL, "malloc");


    while(fscanf(f, "%s", buffer) != EOF){
        long end = ftell(f);
        int len = (int)strlen(buffer);
        long start = end - len;

        char* test = strrchr(buffer, '_');
        if( test != NULL && (strncmp(test, "_test", 5) == 0)){

            struct flock lock;
            lock.l_type = F_WRLCK;
            lock.l_whence = SEEK_SET;
            lock.l_start = start;
            lock.l_len = len;

            int res = fcntl(fd, F_SETLKW, &lock);
            if(res == -1){
                if(errno != EACCES && errno != EAGAIN)
                        check_error(false, "fcntl");
            }
            else{
                check_error(fseek(f, start, SEEK_SET) != -1, "fseek");
                for(int i = 0; i < len; i++)
                        buffer[i] = '#';
                fprintf(f, "%s", buffer);
                lock.l_type = F_UNLCK;
                check_error(fcntl(fd, F_SETLK, &lock) != -1, "fcntl");
            }
        }
    }

    fclose(f);

    free(buffer);

    exit(EXIT_SUCCESS);
}
