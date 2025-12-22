module;
#include <ncurses.h>
export module controller;

#ifdef __INTELLISENSE__
#include "../models/model.cc"
#include "command_invoker.cc"
#include "command_parser.cc"
#else
import model;
import command_invoker;
import command_parser;
#endif

export class Controller {
    Model& model;

    CommandInvoker commandInvoker;
    CommandParser commandParser;

public:
    Controller(Model& m);

    void run();
};
