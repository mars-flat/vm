module substitute_command;

#ifdef __INTELLISENSE__
#include "substitute_command.cc"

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


SubstituteCommand::SubstituteCommand(Model& model, int multiplier, bool isLinewise):
    Command{model, multiplier}, isLinewise{isLinewise} {}

void SubstituteCommand::execute() {
    DocumentBuffer& buf = model.getDocumentBuffer();
    auto [line, col] = buf.getCursor();
    
    if (isLinewise) {
        // S: Erase `multiplier` lines starting at cursor line, leave one empty line
        int totalLines = buf.getLineCount();
        int linesToErase = std::min(multiplier, totalLines - line);
        
        int endLine = line + linesToErase - 1;
        int endLineLen = buf.getLineLength(endLine);
        
        // Erase all content from startLine to endLine, leaving one empty line
        if (endLineLen > 0 || linesToErase > 1) {
            buf.eraseRange(Range{Position{line, 0}, Position{endLine, endLineLen}});
        }
        
        buf.moveCursorToLineStart();
        model.getBottomBar().setStatusMessage("-- INSERT --", true);
        model.setMode(Mode::INSERT);
    } else {
        // s: Erase 'multiplier' chars starting at cursor, enter insert mode
        int lineLen = buf.getLineLength(line);
        int charsToErase = std::min(multiplier, lineLen - col);
        if (charsToErase > 0) {
            Range r{buf.getCursor(), Position{line, col + charsToErase}};
            buf.eraseRange(r);
        }
        model.getBottomBar().setStatusMessage("-- INSERT --", true);
        model.setMode(Mode::INSERT);
    }
}

std::unique_ptr<Command> SubstituteCommand::createRepeatable(int multiplier) {
    return std::make_unique<SubstituteCommand>(model, multiplier, isLinewise);
}

