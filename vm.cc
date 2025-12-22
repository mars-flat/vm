export module vm;

#ifdef __INTELLISENSE__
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


/**
 * The main facade for the `VM` project that initializes and runs the text editor.
 * 
 * The components must be initialized in the order shown due to dependencies.
 * 
 */
export class VM {
    NcursesContext nc;
    Model model;
    StatusView statusView;
    DocumentView docView;
    Controller controller;
public:
    VM(std::string filename);
    void run();
};
