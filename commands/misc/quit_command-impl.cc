module quit_command;

#ifdef __INTELLISENSE__
#include "quit_command.cc"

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

QuitCommand::QuitCommand(Model& model, bool force):
    Command{model, 1},
    force{force} {}

void QuitCommand::execute() {
    if (!force && model.getDocumentBuffer().getHasUnsavedEdits()) {
        // Show error message in bottom bar and stay in command mode
        model.getBottomBar().setPrefix("");
        model.getBottomBar().setText("No write since last change (add ! to override)");
        // Stay in command mode - don't change mode
    } else {
        // No unsaved changes - quit
        model.requestQuit();
        // Return to normal mode (though we're quitting anyway)
        model.setMode(Mode::NORMAL);
    }
}

std::unique_ptr<Command> QuitCommand::createRepeatable(int) {
    return nullptr;
}
