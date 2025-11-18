
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define check_error(cond,msg)\
  do {\
    if (!(cond)) {\
      perror(msg);\
      fprintf(stderr, "File: %s\nFunction: %s\nLine: %d\n", __FILE__, __func__, __LINE__);\
      exit(EXIT_FAILURE);\
    }\
  } while (0)

bool os_create_directory(const char *dirPath) {
  static mode_t mode = 0755;
  return mkdir(dirPath, mode) >= 0;
}

int main(int argc, char **argv) {
    check_error(2 <= argc, "Argument missing");
    check_error(os_create_directory(argv[1]), "Create directory failed");
    return 0;
}
