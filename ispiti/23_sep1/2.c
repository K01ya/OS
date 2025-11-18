#include<stdlib.h>
#include<stdio.h>
#include<errno.h>

#include <sys/stat.h>
#include <sys/types.h>
#include <pwd.h>
#include <grp.h>


#define check_error(cnd, msg)\
    do{\
        if(!(cnd)){\
            perror(msg);\
            fprintf(stderr, "%s\n", msg);\
            exit(EXIT_FAILURE);\
        }\
    }while(0)

int main(int argc, char **argv){

    check_error(argc >= 2, "argc");
    struct stat fInfo;
        for(int i = 1; i < argc; i++){
        check_error(stat(argv[1], &fInfo)!=-1,"stat");

        struct passwd* user = getpwuid(fInfo.st_uid);
        check_error(user != NULL, "getpwuid");
        printf("%s: ", user->pw_name);

        int ngroup = 100;
        gid_t *groups = malloc(sizeof(*groups) * ngroup);
        check_error(groups != NULL, "malloc");

        check_error(getgrouplist(user->pw_name, user->pw_gid, groups, &ngroup) != -1, "getgrlist");

        for(int i = 0; i < ngroup; i++){
            struct group *grupa = getgrgid(groups[i]);
            check_error(grupa != NULL, "getgrgid");
            printf(" %s", grupa->gr_name);
        }
        printf("\n");
        free(groups);
    }

    exit(EXIT_SUCCESS);
}
