module status_view;

#ifdef __INTELLISENSE__
#include "status_view.cc"

#include <string>
#include <stdexcept>

#include "../core/mode.cc"
#include "../models/model.cc"
#include "../models/bottom_bar.cc"
#else
import <string>;
import <stdexcept>;

import mode;
import model;
import bottom_bar;
#endif

#include <ncurses.h>

static constexpr int STATUS_COLOR_PAIR_NORMAL = 1;
static constexpr int STATUS_COLOR_PAIR_ERROR = 2;

void StatusView::drawStatus() {
    const BottomBar& bar = model.getBottomBar();

    const std::string& prefix = bar.getPrefix();
    const std::string& text   = bar.getText();
    bool isBold               = bar.isBoldText();   // or bar.isBold if it's a field
    bool isError              = bar.isErrorText();  // or bar.isError if it's a field

    int colorPair = isError ? STATUS_COLOR_PAIR_ERROR : STATUS_COLOR_PAIR_NORMAL;
    wattron(win, COLOR_PAIR(colorPair));
    if (isBold) wattron(win, A_BOLD);

    mvwprintw(win, 0, 0, "%s", prefix.c_str());
    int textStartCol = static_cast<int>(prefix.size());
    mvwprintw(win, 0, textStartCol, "%s", text.c_str());

    if (isBold) wattroff(win, A_BOLD);
    wattroff(win, COLOR_PAIR(colorPair));

    // if in NORMAL, INSERT, or REPLACE mode, at the bottom right, display cursor position
    Mode mode = model.getMode();
    if (mode == Mode::NORMAL || mode == Mode::INSERT || mode == Mode::REPLACE) {
        auto [lines, cols] = model.getDocumentBuffer().getCursor();
        std::string posStr = "Ln " + std::to_string(lines + 1) + ", Col " + std::to_string(cols + 1);
        int posCol = windowColumns - static_cast<int>(posStr.size()) - 1;
        mvwprintw(win, 0, posCol, "%s", posStr.c_str());
    }
}

void StatusView::render() {
    drawStatus();
}

void StatusView::resize(int lines, int cols) {
    int top = lines - 1;
    if (top < 0) throw std::runtime_error("Cannot resize status view: terminal too small.");
    resizeWindow(1, cols, top, 0);
    update();
}
