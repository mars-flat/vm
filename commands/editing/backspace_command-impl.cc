module backspace_command;

#ifdef __INTELLISENSE__
#include "backspace_command.cc"

#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#include "../../models/document_buffer.cc"
#include "../../core/position.cc"
#else
import <memory>;

import command;
import model;
import document_buffer;
import position;
#endif

BackspaceCommand::BackspaceCommand(Model& model):
    Command{model, 1} {}

void BackspaceCommand::execute() {
    DocumentBuffer& documentBuffer = model.getDocumentBuffer();
    auto [line, col] = documentBuffer.getCursor();
    
    // If at start of line, join with previous line
    if (col == 0) {
        if (line > 0) documentBuffer.joinCursorLineWithPreviousLine();
        // If at first line (line == 0), do nothing
        return;
    }
    
    // Check for 4 consecutive spaces before cursor (soft tab)
    int eraseCount = 1;
    if (col >= 4) {
        const std::string& lineText = documentBuffer.getBuffer().at(line);
        bool allSpaces = true;
        for (int i = col - 4; i < col; ++i) {
            if (lineText[i] != ' ') {
                allSpaces = false;
                break;
            }
        }
        if (allSpaces) eraseCount = 4;
    }
    
    documentBuffer.eraseRange(Range{Position{line, col - eraseCount}, Position{line, col}});
    // since we are in insert mode, move cursor right by one
    documentBuffer.moveCursorRight();
}

std::unique_ptr<Command> BackspaceCommand::createRepeatable(int) {
    return nullptr;
}
