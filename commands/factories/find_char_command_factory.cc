export module find_char_command_factory;

#ifdef __INTELLISENSE__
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

/**
 * Factory for f and F commands that find a character on the current line.
 * 
 * Waits for a single character input, then creates a FindCharCommand.
 * 
 * VIM: `f` followed by char: move forward to next occurrence of char
 * VIM: `F` followed by char: move backward to previous occurrence of char
 */
export class FindCharCommandFactory : public CommandFactory {
    bool forward; // true for f, false for F
    int multiplier;
    bool complete;

public:
    FindCharCommandFactory(bool forward, int multiplier);
    
    std::unique_ptr<Command> feed(Model& m, int key) override;
    bool isComplete() const override { return complete; }
};
