module find_char_command;

#ifdef __INTELLISENSE__
#include "find_char_command.cc"

#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#else
import <memory>;

import command;
import model;
#endif

FindCharCommand::FindCharCommand(Model& model, int multiplier, char targetChar, bool forward):
    Command{model, multiplier}, targetChar{targetChar}, forward{forward} {}

void FindCharCommand::execute() {
    if (forward) {
        model.getDocumentBuffer().moveCursorToNextCharOnLine(targetChar, multiplier);
    } else {
        model.getDocumentBuffer().moveCursorToPrevCharOnLine(targetChar, multiplier);
    }
}

std::unique_ptr<Command> FindCharCommand::createRepeatable(int multiplier) {
    return std::make_unique<FindCharCommand>(model, multiplier, targetChar, forward);
}
