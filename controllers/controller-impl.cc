module controller;

#ifdef __INTELLISENSE__
#include "controller.cc"

#include <memory>

#include "../models/model.cc"
#include "../commands/command.cc"
#include "command_invoker.cc"
#else
import <memory>;

import model;
import command;
import command_invoker;
#endif

#include <ncurses.h>

Controller::Controller(Model& m) : 
    model{m},
    commandInvoker{m},
    commandParser{m, commandInvoker} {}


/**
 * Main application loop.
 */
void Controller::run() {
    model.notifyObservers();

    while (!model.getShouldQuit()) {
        int ch = getch();
        if (ch == KEY_RESIZE) {
            int lines = 0;
            int cols = 0;
            getmaxyx(stdscr, lines, cols);
            if (is_term_resized(lines, cols)) resize_term(lines, cols);
            model.notifyResize(lines, cols);
            model.notifyObservers();
            continue;
        }
        std::unique_ptr<Command> command = commandParser.parseCommand(ch);
        if (command) {
            commandInvoker.runCommand(std::move(command));
        }
        model.notifyObservers();
    }
}
