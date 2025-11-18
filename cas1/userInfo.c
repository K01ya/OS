
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#include <pwd.h>

#define check_error(cond,msg)\
  do {\
    if (!(cond)) {\
      perror(msg);\
      fprintf(stderr, "File: %s\nFunction: %s\nLine: %d\n", __FILE__, __func__, __LINE__);\
      exit(EXIT_FAILURE);\
    }\
  } while (0)

static char* osUsage = "./userInfo username";

bool os_get_user_info(const char* username, FILE* outStream) {

	/* Citamo informacije iz passwd fajla o korisniku sa
	 * korisnickim imenom username.
	 * Funkcija getpwnam vraca pokazivac na staticki alociranu strukturu.
	 *
	 * BITNO: Ovu strukturu nikada ne smemo eksplicitno da oslobadjamo
	 */
	struct passwd* userInfo = getpwnam(username);

	if (userInfo == NULL)
		return false;

	fprintf(outStream, "User name: %s\n", userInfo->pw_name);
	fprintf(outStream, "Numerical user id: %jd\n", (intmax_t)userInfo->pw_uid);
	fprintf(outStream, "Numerical group id: %jd\n", (intmax_t)userInfo->pw_gid);
	fprintf(outStream, "Comment: %s\n", userInfo->pw_gecos);
	fprintf(outStream, "Home directory: %s\n", userInfo->pw_dir);
	fprintf(outStream, "Shell: %s\n", userInfo->pw_shell);

	return true;
}

int main(int argc, char** argv) {

	check_error(argc == 2, osUsage);
	check_error(os_get_user_info(argv[1], stdout), "get user info failed");

	exit(EXIT_SUCCESS);
}
