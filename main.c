#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <getopt.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PROGRAM_NAME "whoami"
#define VERSION "1.1.0"
#define AUTHOR "@eetsucodes"
static void print_help(void) {
    printf("Usage: %s [OPTION]...\n", PROGRAM_NAME);
    printf("Print the username and full name for the current effective user ID.\n\n");
    printf("      --help        display this help and exit\n");
    printf("      --version     output version information and exit\n");
}

static void print_version(void) {
    printf("%s %s, by %s\n", PROGRAM_NAME, VERSION, AUTHOR);
}

// Extract just the full name (not the other info inside the gecos)
static void print_user_info(const struct passwd *pwd) {
    if (pwd->pw_gecos == NULL || pwd->pw_gecos[0] == '\0') {
        printf("%s\n", pwd->pw_name);
        return;
    }

    // Find the first comma
    const char *comma = strchr(pwd->pw_gecos, ',');
    size_t name_len = comma ? (size_t)(comma - pwd->pw_gecos) : strlen(pwd->pw_gecos);

    if (name_len > 0) {
        printf("%s (%.*s)\n", pwd->pw_name, (int)name_len, pwd->pw_gecos);
    } else {
        printf("%s\n", pwd->pw_name);
    }
}

int main(int argc, char *argv[]) {
    static const struct option long_options[] = {
        {"help", no_argument, NULL, 'h'},
        {"version", no_argument, NULL, 'v'},
        {NULL, 0, NULL, 0}
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "", long_options, NULL)) != -1) {
        switch (opt) {
            case 'h':
                print_help();
                return EXIT_SUCCESS;
            case 'v':
                print_version();
                return EXIT_SUCCESS;
            default:
                fprintf(stderr, "Try '%s --help' for info.\n", PROGRAM_NAME);
                return EXIT_FAILURE;
        }
    }

    if (optind < argc) {
        fprintf(stderr, "%s: extra arguments '%s'\n", PROGRAM_NAME, argv[optind]);
        fprintf(stderr, "Try '%s --help' for info.\n", PROGRAM_NAME);
        return EXIT_FAILURE;
    }

    long bufsize = sysconf(_SC_GETPW_R_SIZE_MAX);
    if (bufsize == -1) {
        bufsize = 16384;
    }

    char *buf = malloc((size_t)bufsize);
    if (buf == NULL) {
        perror(PROGRAM_NAME);
        return EXIT_FAILURE;
    }

    uid_t uid = geteuid();
    struct passwd pwd;
    struct passwd *result = NULL;

    int s = getpwuid_r(uid, &pwd, buf, (size_t)bufsize, &result);
    if (result == NULL) {
        if (s == 0) {
            fprintf(stderr, "%s: cannot find name for userID %u\n", PROGRAM_NAME, (unsigned int)uid);
        } else {
            fprintf(stderr, "%s: %s\n", PROGRAM_NAME, strerror(s));
        }
        free(buf);
        return EXIT_FAILURE;
    }

    print_user_info(&pwd);
    free(buf);
    return EXIT_SUCCESS;
}

