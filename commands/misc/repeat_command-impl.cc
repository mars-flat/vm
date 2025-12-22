module repeat_command;

#ifdef __INTELLISENSE__
#include "repeat_command.cc"

#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#include "../../controllers/command_invoker.cc"
#else
import <memory>;

import command;
import model;
import command_invoker;
#endif


RepeatCommand::RepeatCommand(Model& model, int multiplier, CommandInvoker& invoker):
    Command{model, multiplier}, invoker{invoker} {}

void RepeatCommand::execute() {
    invoker.repeatLast(multiplier);
}

std::unique_ptr<Command> RepeatCommand::createRepeatable(int) {
    // Repeat command is not repeatable itself
    return nullptr;
}

