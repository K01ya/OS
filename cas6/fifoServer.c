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

    int rez = mkfifo(argv[1], 0600);
    if(rez == -1){
            check_error(errno == EEXIST, "fajl vec postoji");

            struct stat finfo;
            check_error(stat(argv[1], &finfo), "stat");
            check_error(S_ISFIFO(finfo.st_mode), "nije fifo");
    }

    int fd = open(argv[1], O_RDONLY);
	check_error(fd != -1, "open failed");

	char buf[MAX_SIZE];
	int readBytes = 0;

	/* dok god je otvoren drugi kraj fifo fajla
	 * redom se citaju brojevi koje generise klijent
	 */
	while ((readBytes = read(fd, buf, MAX_SIZE)) > 0) {

		int broj;
		sscanf(buf, "%d", &broj);

		printf("Received number: '%d'\n", broj);
	}

	/* provera da li je read uspesno zavrsen */
	check_error(readBytes != -1, "read failed");

	/* zatvaranje fajla */
	close(fd);

    exit(EXIT_SUCCESS);
}
