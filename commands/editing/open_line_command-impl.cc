module open_line_command;

#ifdef __INTELLISENSE__
#include "open_line_command.cc"

#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#include "../../models/document_buffer.cc"
#else
import <memory>;

import command;
import model;
import document_buffer;
#endif


OpenLineCommand::OpenLineCommand(Model& model, int multiplier, bool above):
    Command{model, multiplier}, above{above} {}

void OpenLineCommand::execute() {
    DocumentBuffer& documentBuffer = model.getDocumentBuffer();
    
    if (above) {
        model.getBottomBar().setStatusMessage("---INSERT --", true);
        model.setMode(Mode::INSERT);
        documentBuffer.moveCursorToLineStart();
        documentBuffer.insertTextAtCursor("\n");
        documentBuffer.moveCursorUp();
    } else {
        model.getBottomBar().setStatusMessage("---INSERT --", true);
        model.setMode(Mode::INSERT);
        documentBuffer.moveCursorToLineEnd();
        documentBuffer.moveCursorRight();
        documentBuffer.insertTextAtCursor("\n");
    }
}

std::unique_ptr<Command> OpenLineCommand::createRepeatable(int multiplier) {
    return std::make_unique<OpenLineCommand>(model, multiplier, above);
}

