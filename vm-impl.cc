module vm;

#ifdef __INTELLISENSE__
#include "vm.cc"

#include <string>

#include "lib/ncurses_context.cc"
#include "models/model.cc"
#include "views/document_view.cc"
#include "views/status_view.cc"
#include "controllers/controller.cc"
#else
import <string>;

import ncurses_context;
import model;
import document_view;
import status_view;
import controller;
#endif

VM::VM(std::string filename):
    nc{},
    model{filename},
    statusView{1, nc.getScreenColumns(), nc.getScreenLines() - 1, 0, model},
    docView{nc.getScreenLines() - 1, nc.getScreenColumns(), 0, 0, model},
    controller{model} {}

void VM::run() {
    controller.run();
}
