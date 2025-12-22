module paste_command;

#ifdef __INTELLISENSE__
#include "paste_command.cc"

#include <string>
#include <memory>
#include <optional>

#include "../command.cc"
#include "../../models/model.cc"
#include "../../models/document_buffer.cc"
#else
import <string>;
import <memory>;
import <optional>;

import command;
import model;
import document_buffer;
#endif

PasteCommand::PasteCommand(Model& model, int multiplier, bool after):
    Command{model, multiplier}, after{after} {}

void PasteCommand::execute() {
    DocumentBuffer& documentBuffer = model.getDocumentBuffer();
    
    std::optional<std::string> clipboardOpt = documentBuffer.getClipboard();
    if (!clipboardOpt.has_value()) return;  // nothing to paste
    
    std::string text = clipboardOpt.value();
    bool linewise = documentBuffer.getWasLastYankLinewise();
    
    for (int i = 0; i < multiplier; ++i) {
        if (linewise) {
            // Linewise paste: insert as new line(s)
            int line = documentBuffer.getCursor().line;
            
            if (after) {
                // p: paste below current line
                documentBuffer.moveCursorToStartOfLine(line);
                documentBuffer.moveCursorToLineEnd();
                documentBuffer.insertTextAtCursor("\n" + text);
            } else {
                // P: paste above current line
                documentBuffer.moveCursorToStartOfLine(line);
                documentBuffer.insertTextAtCursor(text + "\n");
                // Move cursor back to the inserted line
                documentBuffer.moveCursorToStartOfLine(line);
            }
        } else {
            // characterwise paste
            if (after) {
                // p: paste after cursor
                documentBuffer.moveCursorRight();
            }
            // P: paste at cursor position (no movement needed)
            documentBuffer.insertTextAtCursor(text);
        }
    }
    
    // clamp cursor for normal mode
    documentBuffer.clampCursorOnEditModeExit();
}

std::unique_ptr<Command> PasteCommand::createRepeatable(int multiplier) {
    return std::make_unique<PasteCommand>(model, multiplier, after);
}
