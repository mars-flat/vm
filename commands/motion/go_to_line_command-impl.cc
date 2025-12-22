module go_to_line_command;

#ifdef __INTELLISENSE__
#include "go_to_line_command.cc"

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

GoToLineCommand::GoToLineCommand(Model& model, int lineNum):
    Command{model, 1},
    lineNum{lineNum} {}

void GoToLineCommand::execute() {
    // Move cursor to the specified line (lineNum is already 0-based)
    model.getDocumentBuffer().moveCursorToStartOfLine(lineNum);
    // Return to normal mode
    model.setMode(Mode::NORMAL);
}

std::unique_ptr<Command> GoToLineCommand::createRepeatable(int multiplier) {
    return std::make_unique<GoToLineCommand>(model, lineNum);
}
