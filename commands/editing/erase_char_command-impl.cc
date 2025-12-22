module erase_char_command;

#ifdef __INTELLISENSE__
#include "erase_char_command.cc"

#include <memory>
#include <algorithm>

#include "../command.cc"
#include "../../models/model.cc"
#include "../../models/document_buffer.cc"
#include "../../core/position.cc"
#else
import <memory>;
import <algorithm>;

import command;
import model;
import document_buffer;
import position;
#endif


EraseCharCommand::EraseCharCommand(Model& model, int multiplier, bool forward):
    Command{model, multiplier}, forward{forward} {}

void EraseCharCommand::execute() {
    DocumentBuffer& documentBuffer = model.getDocumentBuffer();
    Position cursor = documentBuffer.getCursor();
    
    if (forward) {
        // x: Erase `multiplier` chars starting at cursor
        int lineLen = documentBuffer.getLineLength(cursor.line);
        if (lineLen == 0) return;
        
        int charsToErase = std::min(multiplier, lineLen - cursor.col);
        if (charsToErase > 0) {
            Range r{cursor, Position{cursor.line, cursor.col + charsToErase}};
            std::string erased = documentBuffer.eraseRange(r);

            // vim behavior: store erased text in clipboard
            documentBuffer.setClipboard(erased, false);
        }
    } else {
        // X: Erase `multiplier` chars before cursor (no-op if at column 0)
        if (cursor.col == 0) return;
        
        int charsToErase = std::min(multiplier, cursor.col);
        if (charsToErase > 0) {
            Position start{cursor.line, cursor.col - charsToErase};
            Range r{start, cursor};
            std::string erased = documentBuffer.eraseRange(r);
            documentBuffer.setClipboard(erased, false);
        }
    }
}

std::unique_ptr<Command> EraseCharCommand::createRepeatable(int multiplier) {
    return std::make_unique<EraseCharCommand>(model, multiplier, forward);
}
