module command_invoker;

#ifdef __INTELLISENSE__
#include "command_invoker.cc"

#include <memory>

#include "command.cc"
#include "../models/model.cc"
#else
import <memory>;

import command;
import model;
#endif

CommandInvoker::CommandInvoker(Model& model) : model{model}, lastChange{nullptr} {}

void CommandInvoker::runCommand(std::unique_ptr<Command> cmd) {
    if (cmd->newChange()) {
        if (cmd->pushToUndoStack()) model.getDocumentHistory().saveSnapshot();
        lastChange = cmd->createRepeatable();
    }
    cmd->execute();
}

void CommandInvoker::repeatLast(int count) {
    if (!lastChange) return;
    // Create ONE command with the full multiplier - single undo unit
    runCommand(lastChange->createRepeatable(count));
}
