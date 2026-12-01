#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <unistd.h>
#include "term.h"

#include <time.h>

struct timespec ts = {
    .tv_sec = 1,
    .tv_nsec = 0
};


int main(void) {
    enum Key k;
    term_init();

    while (1) {
        k = term_read_key(STDIN_FILENO);
        if (k == KEY_ERROR) {
            break;
        }

        printf("%d\n", k);
        fflush(stdout);
        nanosleep(&ts, NULL);
    }

    return 0;
}
