module write_quit_command;

#ifdef __INTELLISENSE__
#include "write_quit_command.cc"

#include <memory>

#include "../command.cc"
#include "../mode/mode_change_command.cc"
#include "../../models/model.cc"
#else
import <memory>;

import command;
import mode_change_command;
import model;
#endif

WriteQuitCommand::WriteQuitCommand(Model& model):
    Command{model, 1} {}

void WriteQuitCommand::execute() {
    // Write first
    model.getFileIO().save();
    model.getDocumentBuffer().setHasUnsavedEdits(false);
    // Then quit
    model.requestQuit();
    // Return to normal mode (though we're quitting anyway)
    model.setMode(Mode::NORMAL);
}

std::unique_ptr<Command> WriteQuitCommand::createRepeatable(int) {
    return nullptr;
}
