#include <stdio.h>
#include <unistd.h>
#include "term.h"

int main(){

    char c;
    unsigned short row;
    unsigned short col;

    term_init();
    
    term_get_size(&row, &col);

    term_move_cursor(row,col);
    fflush(stdout);
    

    while (read(STDIN_FILENO, &c, 1) == 0){
        continue;
    }

    return 0;

}
