module ncurses_context;

#ifdef __INTELLISENSE__
#include "ncurses_context.cc"
#include <string>
#else
import <string>;
#endif

#include <ncurses.h>

NcursesContext::NcursesContext() {
    initscr();
    set_escdelay(0);
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(1);
    if (has_colors()) {
        start_color();
        use_default_colors();
        init_pair(1, COLOR_BLACK, -1);
        init_pair(2, COLOR_WHITE, COLOR_RED); // red highlight
        init_pair(3, COLOR_YELLOW, -1);
        init_pair(4, COLOR_BLUE, -1);

        // syntax highlighting
        init_pair(10, COLOR_YELLOW, -1); // keyword
        init_pair(11, COLOR_RED, -1); // numeric
        init_pair(12, COLOR_CYAN, -1); // string
        init_pair(13, COLOR_GREEN, -1); // identifier
        init_pair(14, COLOR_BLUE, -1); // comment
        init_pair(15, COLOR_MAGENTA, -1); // preprocessor
        init_pair(16, COLOR_WHITE, COLOR_RED); // mismatched bracket
        // anything else should use default colors
    }
    refresh();
}

NcursesContext::~NcursesContext() {
    endwin();
}

int NcursesContext::getScreenLines() {
    return LINES;
}

int NcursesContext::getScreenColumns() {
    return COLS;
}
