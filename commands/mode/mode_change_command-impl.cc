module mode_change_command;

#ifdef __INTELLISENSE__
#include "mode_change_command.cc"

#include <memory>

#include "../command.cc"
#include "../../models/model.cc"

#else
import <memory>;

import command;
import model;
#endif


ModeChangeCommand::ModeChangeCommand(Model& model, ModeKind kind):
    Command{model, 1}, kind{kind} {}

void ModeChangeCommand::execute() {
    switch (kind) {
        case ModeKind::NORMAL_MODE:
            model.setMode(Mode::NORMAL);
            model.getDocumentBuffer().moveCursorLeft();
            break;
        case ModeKind::INSERT_CHAR_BEFORE:
            model.getBottomBar().setStatusMessage("-- INSERT --", true);
            model.setMode(Mode::INSERT);
            break;
        case ModeKind::INSERT_CHAR_AFTER:
            model.getBottomBar().setStatusMessage("-- INSERT --", true);
            model.setMode(Mode::INSERT);
            model.getDocumentBuffer().moveCursorRight();
            break;
        case ModeKind::INSERT_START_OF_LINE:
            model.getBottomBar().setStatusMessage("-- INSERT --", true);
            model.setMode(Mode::INSERT);
            model.getDocumentBuffer().moveCursorToLineFirstNonBlank();
            break;
        case ModeKind::INSERT_END_OF_LINE:
            model.getBottomBar().setStatusMessage("-- INSERT --", true);
            model.setMode(Mode::INSERT);
            model.getDocumentBuffer().moveCursorToLineEnd();
            model.getDocumentBuffer().moveCursorRight();
            break;
        case ModeKind::REPLACE_MODE:
            model.getBottomBar().setStatusMessage("-- REPLACE --", true);
            model.setMode(Mode::REPLACE);
            break;
        case ModeKind::COMMAND_MODE:
            model.getBottomBar().setPrefix(":");
            model.setMode(Mode::COMMAND);
            break;
        case ModeKind::SEARCH_FORWARD:
            model.getBottomBar().setPrefix("/");
            model.setMode(Mode::SEARCH_FORWARD);
            break;
        case ModeKind::SEARCH_BACKWARD:
            model.getBottomBar().setPrefix("?");
            model.setMode(Mode::SEARCH_BACKWARD);
            break;
    }
}

std::unique_ptr<Command> ModeChangeCommand::createRepeatable(int) {
    return nullptr;
}
