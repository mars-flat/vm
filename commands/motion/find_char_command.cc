export module find_char_command;

#ifdef __INTELLISENSE__
#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#else
import <memory>;

import command;
import model;
#endif

/**
 * Moves the cursor to the next or previous occurrence of a character on the current line.
 * Satisfies behavior for `f` and `F` commands in NORMAL mode.
 * 
 * - `f{char}` moves forward to next occurrence of {char}
 * - `F{char}` moves backward to previous occurrence of {char}
 */
export class FindCharCommand final : public Command {
    char targetChar;
    bool forward;  // true for 'f', false for 'F'
public:
    FindCharCommand(Model& model, int multiplier, char targetChar, bool forward);

    void execute() override;
    
    bool newChange() const override { return false; }

    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};
