/* Program rekurzivno izdvaja sve fajlove koji su modifikovani
 * u poslednjih n dana u direktorijumu na putanji koju prosledi korisnik
 *
 * Primer poziva:
 * ./filterByTime dirPath days
 */
#define _XOPEN_SOURCE 700
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include <errno.h>
#include <ftw.h>

#include <string.h>
#include <time.h>

/* makro za proveru gresaka */
#define check_error(cond,msg)\
  do {\
    if (!(cond)) {\
      perror(msg);\
      fprintf(stderr, "File: %s\nFunction: %s\nLine: %d\n", __FILE__, __func__, __LINE__);\
      exit(EXIT_FAILURE);\
    }\
  } while (0)

#define DAY_IN_SEC (24*60*60)

int days = 0;

int f(const char* path, const struct stat *sb, int typeflag, struct FTW *ftwbuf){
    time_t now = time(NULL);
    check_error(now != -1, "time");

    time_t dif = now - sb->st_mtime;
    if(dif/DAY_IN_SEC < days)
        printf("%s\n", path);

    return 0;
}

int main(int argc, char** argv) {


    check_error(argc==3, "argc");

    days = atoi(argv[2]);

    struct stat Finfo;
    check_error(stat(argv[1], &Finfo) != -1, "stat");

    check_error(S_ISDIR(Finfo.st_mode), "not dir");

    check_error(nftw(argv[1], f, 50, 0) != -1, "nftw");

	exit(EXIT_SUCCESS);
}
