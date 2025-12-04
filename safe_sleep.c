#define _POSIX_C_SOURCE 200112L

#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int main(int argc, char* argv[]) {
    int seconds=5;
    struct timespec t = {0};
    struct timespec remain = {0};


    if (argc < 2) goto sleep;

    char* s = argv[1];
    char* end = NULL;
    seconds = strtoll(s, &end, 10);
    if (*end != '\0') {
        fprintf(stderr, "%s: Malformed integer: %s\n", argv[0], argv[1]);
        exit(1);
    }
    if (seconds < 0) {
        fprintf(stderr, "%s: Refusing to sleep less than 0 seconds.\n", argv[0]);
        exit(1);
    }
    if (seconds > 24 * 60 * 60) {
        fprintf(stderr, "%s: Refusing to sleep more than one day.\n", argv[0]);
        exit(1);
    }


sleep:
    t.tv_sec = seconds;
    int result = clock_nanosleep(CLOCK_MONOTONIC, 0, &t, &remain);
    if (result) {
        fprintf(stderr, "%s: Interrupted.\n", argv[0]);
        exit(1);
    }
    return 0;
}
