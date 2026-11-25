#include "term.h"

#include <sys/ioctl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>

static struct termios old_termios, new_termios;
static struct winsize w;

void term_reset(void);
void term_clear(void);

int  term_init(void){
    if (tcgetattr(STDIN_FILENO, &old_termios) == -1){
        perror("tcgetattr");
        return -1;
    }

    new_termios = old_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    new_termios.c_cc[VMIN] = 0;
    new_termios.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &new_termios) == -1){
        perror("tcsetattr");
        return -1;
    }

    write(STDOUT_FILENO, ALT_SCREEN_ON, sizeof(ALT_SCREEN_ON) - 1);
    write(STDOUT_FILENO, CLEAR_SCREEN, sizeof(CLEAR_SCREEN) -1);
    write(STDOUT_FILENO, CURSOR_HOME, sizeof(CURSOR_HOME) - 1);

    atexit(term_reset);

    return 0;

}


void term_cursor_hide(void);
void term_cursor_show(void);

int term_get_size(unsigned short *row,
                  unsigned short *col);









