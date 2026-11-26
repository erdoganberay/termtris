#include <stdio.h>
#include <unistd.h>
#include "term.h"

int main(){

    char c;
    unsigned short row;
    unsigned short col;

    term_init();
    
    term_get_size(&row, &col);
    printf("row: %d col: %d", row,col);
    fflush(stdout);
    

    while (read(STDIN_FILENO, &c, 1) == 0){
        continue;
    }

    return 0;

}
