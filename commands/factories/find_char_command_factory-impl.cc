module find_char_command_factory;

#ifdef __INTELLISENSE__
#include "find_char_command_factory.cc"

#include <memory>

#include "../command.cc"
#include "../command_factory.cc"
#include "../motion/find_char_command.cc"
#include "../../models/model.cc"
#else
import <memory>;

import command;
import command_factory;
import find_char_command;
import model;
#endif

FindCharCommandFactory::FindCharCommandFactory(bool forward, int multiplier):
    forward{forward}, multiplier{multiplier}, complete{false} {}

std::unique_ptr<Command> FindCharCommandFactory::feed(Model& m, int key) {
    // ESC cancels the operation
    if (key == 27) {
        complete = true;
        return nullptr;
    }
    
    // Accept any printable character (ASCII 32 to 126)
    if (key >= 32 && key <= 126) {
        complete = true;
        char targetChar = static_cast<char>(key);
        return std::make_unique<FindCharCommand>(m, multiplier, targetChar, forward);
    }
    
    // Non-printable key cancels the operation
    complete = true;
    return nullptr;
}
