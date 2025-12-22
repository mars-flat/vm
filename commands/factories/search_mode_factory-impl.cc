module search_mode_factory;

#ifdef __INTELLISENSE__
#include "search_mode_factory.cc"

#include <memory>
#include <string>

#include "../command.cc"
#include "../command_factory.cc"
#include "../mode/mode_change_command.cc"
#include "../motion/search_command.cc"
#include "../../models/model.cc"
#include "../../core/mode.cc"
#else
import <memory>;
import <string>;

import command;
import command_factory;
import mode_change_command;
import search_command;
import model;
import mode;
#endif

#include <ncurses.h>

SearchModeFactory::SearchModeFactory(bool forward):
    buffer{},
    complete{false},
    searchForward{forward}
    {}

std::unique_ptr<Command> SearchModeFactory::feed(Model& model, int key) {
    std::string prefix = searchForward ? "/" : "?";
    
    // ESC - cancel search, return to normal mode
    if (key == 27) {
        complete = true;
        model.getBottomBar().reset();
        return std::make_unique<ModeChangeCommand>(model, ModeKind::NORMAL_MODE);
    }
    
    // Enter - execute search
    if (key == '\n' || key == KEY_ENTER) {
        // return to normal mode
        model.setMode(Mode::NORMAL);
        model.getBottomBar().reset();
        complete = true;
        
        if (buffer.empty()) {
            bool reverseDirection = !searchForward;
            return std::make_unique<SearchCommand>(model, 1, reverseDirection);
        }
        
        // Execute search with the pattern
        return std::make_unique<SearchCommand>(model, 1, buffer, searchForward);
    }
    
    // Backspace
    if (key == KEY_BACKSPACE || key == 127) {
        if (buffer.empty()) {
            // Empty buffer and backspace: cancel and return to normal mode
            model.getBottomBar().reset();
            complete = true;
            return std::make_unique<ModeChangeCommand>(model, ModeKind::NORMAL_MODE);
        } else {
            buffer.pop_back();
            model.getBottomBar().setPrefix(prefix);
            model.getBottomBar().setText(buffer);
            model.getBottomBar().setCursorPosition(buffer.size());
            return nullptr;
        }
    }
    
    // Printable characters (ASCII 32 to 126)
    if (key >= 32 && key <= 126) {
        buffer += static_cast<char>(key);
        model.getBottomBar().setPrefix(prefix);
        model.getBottomBar().setText(buffer);
        model.getBottomBar().setCursorPosition(buffer.size());
        return nullptr;
    }
    
    // Unhandled key - ignore
    return nullptr;
}
