module operator_command;


#ifdef __INTELLISENSE__
#include "operator_command.cc"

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


OperatorCommand::OperatorCommand(Model& model, int multiplier, OperatorKind opKind, SimpleMotionKind motion, bool linewise):
    Command{model, multiplier}, 
    opKind{opKind}, 
    motion{motion}, 
    linewise{linewise} {}

void OperatorCommand::execute() {
    DocumentBuffer& documentBuffer = model.getDocumentBuffer();
    Position start = documentBuffer.getCursor();
    Position end = start; // note that end is exclusive
    
    // Calculate end position based on motion (without moving cursor)
    switch (motion) {
        case SimpleMotionKind::LEFT:
            end = documentBuffer.left(multiplier);
            break;
        case SimpleMotionKind::RIGHT:
            end = documentBuffer.right(multiplier);
            break;
        case SimpleMotionKind::UP:
            end = documentBuffer.up(multiplier);
            break;
        case SimpleMotionKind::DOWN:
            end = documentBuffer.down(multiplier);
            break;
        case SimpleMotionKind::WORD_NEXT:
            end = documentBuffer.startOfNextWord(multiplier);
            // if the end is the same as start, set the end to the end of the line
            if (end.line == start.line && end.col == start.col) {
                end = documentBuffer.lineEnd();
                end.col += 1;
            }
            break;
        case SimpleMotionKind::WORD_START_BEFORE_CURSOR:
            end = documentBuffer.startOfPrevWord(multiplier);
            break;
        case SimpleMotionKind::LINE_FIRST_NON_BLANK:
            end = documentBuffer.lineFirstNonBlank();
            break;
        case SimpleMotionKind::LINE_START:
            end = documentBuffer.lineStart();
            break;
        case SimpleMotionKind::LINE_END:
            end = documentBuffer.lineEnd();
            end.col += 1;
            break;
        case SimpleMotionKind::MATCHING_PAREN:
            end = documentBuffer.matchingParen();
            end.col += 1;
            break;
        case SimpleMotionKind::FIRST_LINE_START:
            end = documentBuffer.firstLineStart();
            break;
        case SimpleMotionKind::LAST_LINE_START:
            end = documentBuffer.lastLineStart();
            break;
        case SimpleMotionKind::NONE:
            break;
    }
    
    // Determine range (ensure start <= end)
    Position rangeStart = start;
    Position rangeEnd = end;

    if (start.line > end.line || (start.line == end.line && start.col > end.col)) {
        rangeStart = end;
        rangeEnd = start;
    }

    // For linewise operations, expand to full lines
    if (linewise) {
        rangeStart.col = 0;
        // For linewise, we erase from rangeStart.line to rangeStart.line + (multiplier - 1)
        int endLine = rangeStart.line + multiplier;
        int lastLine = documentBuffer.getLineCount() - 1;
        
        if (endLine > lastLine) {
            // Erase rest of file
            rangeEnd.line = lastLine;
            rangeEnd.col = documentBuffer.getLineLength(lastLine);
        } else {
            // Erase up to start of next line
            rangeEnd.line = endLine;
            rangeEnd.col = 0;
        }
    }
    
    Range range{rangeStart, rangeEnd};
    
    // Perform the operation and store to clipboard
    switch (opKind) {
        case OperatorKind::ERASE: {
            std::string erased = documentBuffer.eraseRange(range);
            if (linewise && !erased.empty() && erased.back() == '\n') erased.pop_back();
            documentBuffer.setClipboard(erased, linewise);
            break;
        }
        case OperatorKind::CHANGE: {
            std::string erased = documentBuffer.eraseRange(range);
            if (linewise && !erased.empty() && erased.back() == '\n') erased.pop_back();
            documentBuffer.setClipboard(erased, linewise);
            model.setMode(Mode::INSERT);
            break;
        }
        case OperatorKind::YANK: {
            std::string yanked = documentBuffer.yankRange(range);
            if (linewise && !yanked.empty() && yanked.back() == '\n') yanked.pop_back();
            documentBuffer.setClipboard(yanked, linewise);
            // For yank, move cursor to start of range
            documentBuffer.moveCursorToStartOfLine(rangeStart.line);
            break;
        }
    }
}

std::unique_ptr<Command> OperatorCommand::createRepeatable(int multiplier) {
    return std::make_unique<OperatorCommand>(model, multiplier, opKind, motion, linewise);
}

