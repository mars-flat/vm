module write_command;

#ifdef __INTELLISENSE__
#include "write_command.cc"

#include <memory>

#include "../command.cc"
#include "../mode/mode_change_command.cc"
#include "../../models/model.cc"
#include "../../models/file_io.cc"
#else
import <memory>;

import command;
import mode_change_command;
import model;
import file_io;
#endif

WriteCommand::WriteCommand(Model& model):
    Command{model, 1},
    outputFileName{} {}

WriteCommand::WriteCommand(Model& model, std::string outputFileName):
    Command{model, 1},
    outputFileName{std::move(outputFileName)} {}

void WriteCommand::execute() {
    FileWriteResult result = outputFileName.empty()
        ? model.getFileIO().save()
        : model.getFileIO().saveAs(outputFileName);
    if (result.success) {
        model.getBottomBar().setStatusMessage(result.message, false);
        model.getDocumentBuffer().setHasUnsavedEdits(false);
    } else {
        model.getBottomBar().setStatusMessage(result.message, false, true);
    }
    // Return to normal mode
    model.setMode(Mode::NORMAL);
}

std::unique_ptr<Command> WriteCommand::createRepeatable(int) {
    return nullptr;
}
