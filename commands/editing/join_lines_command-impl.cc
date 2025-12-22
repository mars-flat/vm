module join_lines_command;

#ifdef __INTELLISENSE__
#include "join_lines_command.cc"

#include <memory>
#include <algorithm>

#include "../command.cc"
#include "../../models/model.cc"
#else
import <memory>;

import command;
import model;
#endif

JoinLinesCommand::JoinLinesCommand(Model& model, int multiplier):
    // minimum 2 lines to join (J should join current + next)
    Command{model, std::max(2, multiplier)} {}

void JoinLinesCommand::execute() {
    model.getDocumentBuffer().joinLinesWithSpaceNormalization(multiplier);
}

std::unique_ptr<Command> JoinLinesCommand::createRepeatable(int multiplier) {
    return std::make_unique<JoinLinesCommand>(model, multiplier);
}
