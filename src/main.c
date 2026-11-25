#include <stdio.h>
#include <unistd.h>
#include "term.h"

int main(){

    char c;

    term_init();

    while (read(STDIN_FILENO, &c, 1) == 0){
        write(STDOUT_FILENO, "test", sizeof("test") - 1);
    }

    return 0;

}
