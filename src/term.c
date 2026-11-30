#include "term.h"

#include <sys/ioctl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>

static struct termios old_termios, new_termios;
static struct winsize w;


int term_get_size(unsigned short *row, unsigned short *col){
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) {
    perror("ioctl");
    return -1;
    }

    *row = w.ws_row;
    *col = w.ws_col;

    return 0;
}



void term_reset(void){
    write(STDOUT_FILENO, RESET, sizeof(RESET) - 1);
    write(STDOUT_FILENO, CURSOR_SHOW, sizeof(CURSOR_SHOW) - 1);
    write(STDOUT_FILENO, ALT_SCREEN_OFF, sizeof(ALT_SCREEN_OFF) - 1);
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &old_termios) == -1 ){
        perror("tcsetattr");
    }
}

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

int term_move_cursor(unsigned int row , unsigned int col){
    char buf[64];
    int n;

    n = snprintf(buf,sizeof(buf),CSI "%u;%uH", row,col);

    if (n<0)
        return -1;

    write(STDOUT_FILENO, buf, n);
    return 0;
}

int term_get_cursor_pos(unsigned int *row, unsigned int *col){
    write(STDOUT_FILENO, CURSOR_STATUS, sizeof(CURSOR_STATUS));
    // TODO: read function

}


void term_cursor_hide(void){
    write(STDOUT_FILENO, CURSOR_HIDE, sizeof(CURSOR_HIDE) -1);
}
void term_cursor_show(void){
    write(STDOUT_FILENO, CURSOR_SHOW, sizeof(CURSOR_SHOW) -1);

}


void term_clear(void){
    write(STDOUT_FILENO, CLEAR_SCREEN, sizeof(CLEAR_SCREEN) - 1);
}

int term_read_input(int fd, char *buf, size_t size) {
	int n = read(fd, buf, size);
    return n;
}

enum Key term_parse_input(char *buf){
    //TODO
}







