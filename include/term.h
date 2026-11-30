#ifndef TERM_H
#define TERM_H

#include <stddef.h>

/* Escape and [ characters*/
#define ESC "\x1b"
#define CSI ESC "["

/* Reset and text styles */
#define RESET       CSI "0m"
#define BOLD        CSI "1m"
#define DIM         CSI "2m"
#define ITALIC      CSI "3m"
#define UNDERLINE   CSI "4m"
#define BLINK       CSI "5m"
#define REVERSE     CSI "7m"
#define HIDDEN      CSI "8m"
#define STRIKE      CSI "9m"

/* Foreground colors */
#define BLACK       CSI "30m"
#define RED         CSI "31m"
#define GREEN       CSI "32m"
#define YELLOW      CSI "33m"
#define BLUE        CSI "34m"
#define MAGENTA     CSI "35m"
#define CYAN        CSI "36m"
#define WHITE       CSI "37m"

/* Bright foreground colors */
#define BRIGHT_BLACK    CSI "90m"
#define BRIGHT_RED      CSI "91m"
#define BRIGHT_GREEN    CSI "92m"
#define BRIGHT_YELLOW   CSI "93m"
#define BRIGHT_BLUE     CSI "94m"
#define BRIGHT_MAGENTA  CSI "95m"
#define BRIGHT_CYAN     CSI "96m"
#define BRIGHT_WHITE    CSI "97m"

/* Background colors */
#define BG_BLACK    CSI "40m"
#define BG_RED      CSI "41m"
#define BG_GREEN    CSI "42m"
#define BG_YELLOW   CSI "43m"
#define BG_BLUE     CSI "44m"
#define BG_MAGENTA  CSI "45m"
#define BG_CYAN     CSI "46m"
#define BG_WHITE    CSI "47m"

/* Bright background colors */
#define BG_BRIGHT_BLACK    CSI "100m"
#define BG_BRIGHT_RED      CSI "101m"
#define BG_BRIGHT_GREEN    CSI "102m"
#define BG_BRIGHT_YELLOW   CSI "103m"
#define BG_BRIGHT_BLUE     CSI "104m"
#define BG_BRIGHT_MAGENTA  CSI "105m"
#define BG_BRIGHT_CYAN     CSI "106m"
#define BG_BRIGHT_WHITE    CSI "107m"

/* Cursor control */
#define CURSOR_HOME         CSI "H"
#define CURSOR_SAVE         ESC "7"
#define CURSOR_RESTORE      ESC "8"
#define CURSOR_HIDE         CSI "?25l"
#define CURSOR_SHOW         CSI "?25h"
#define CURSOR_STATUS       CSI "6n"

/* Screen clearing */
#define CLEAR_SCREEN        CSI "2J"
#define CLEAR_SCROLLBACK    CSI "3J"
#define CLEAR_LINE          CSI "2K"
#define CLEAR_TO_EOL        CSI "0K"
#define CLEAR_TO_SOL        CSI "1K"

/* Alternate screen buffer */
#define ALT_SCREEN_ON       CSI "?1049h"
#define ALT_SCREEN_OFF      CSI "?1049l"


enum Key {
    KEY_LEFT,
    KEY_RIGHT,
    KEY_UP,
    KEY_DOWN,
    KEY_ENTER,
    KEY_Q,
    KEY_UNKNOWN,
};


int  term_init(void);
void term_reset(void);
void term_clear(void);

void term_cursor_hide(void);
void term_cursor_show(void);
int term_move_cursor(unsigned int row , unsigned int col);
int term_get_cursor_pos(unsigned int *row, unsigned int *col);

enum Key term_parse_input(char *buf);
int term_read_input(int fd,char *buf, size_t size);

int term_get_size(unsigned short *row,
                  unsigned short *col);

#endif /* TERM_H */
