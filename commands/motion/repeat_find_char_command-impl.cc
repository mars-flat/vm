module repeat_find_char_command;

#ifdef __INTELLISENSE__
#include "repeat_find_char_command.cc"

#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#else
import <memory>;

import command;
import model;
#endif

RepeatFindCharCommand::RepeatFindCharCommand(Model& model, int multiplier):
    Command{model, multiplier} {}

void RepeatFindCharCommand::execute() {
    model.getDocumentBuffer().repeatLastCharSearchMovement(multiplier);
}

std::unique_ptr<Command> RepeatFindCharCommand::createRepeatable(int multiplier) {
    return std::make_unique<RepeatFindCharCommand>(model, multiplier);
}
