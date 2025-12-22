module view;

#ifdef __INTELLISENSE__
#include "view.cc"

#include "../core/observer.cc"
#include "../models/model.cc"
#else
import observer;
import model;
#endif

#include <ncurses.h>

View::View(int windowLines, int windowColumns, int topMostLine, int leftMostCol, Model& m): 
    model{m}, 
    win{newwin(windowLines, windowColumns, topMostLine, leftMostCol)}, 
    windowLines{windowLines}, 
    windowColumns{windowColumns},
    topmostLine{topMostLine},
    leftmostColumn{leftMostCol} 
{
    model.attachObserver(this);
}

View::~View() {
    model.detachObserver(this);
    delwin(win);
}

void View::update() {
    wclear(win);
    render();
    wrefresh(win);
}

void View::resizeWindow(int windowLines, int windowColumns, int topMostLine, int leftMostCol) {
    wresize(win, windowLines, windowColumns);
    mvwin(win, topMostLine, leftMostCol);

    this->windowLines = windowLines;
    this->windowColumns = windowColumns;
    this->topmostLine = topMostLine;
    this->leftmostColumn = leftMostCol;
}