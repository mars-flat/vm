module undo_command;

#ifdef __INTELLISENSE__
#include "undo_command.cc"

#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#else
import <memory>;

import command;
import model;
#endif


UndoCommand::UndoCommand(Model& model, int multiplier):
    Command{model, multiplier} {}

void UndoCommand::execute() {
    for (int i = 0; i < multiplier; ++i) {
        if (!model.getDocumentHistory().undo()) break;
    }
}

std::unique_ptr<Command> UndoCommand::createRepeatable(int multiplier) {
    return std::make_unique<UndoCommand>(model, multiplier);
}

