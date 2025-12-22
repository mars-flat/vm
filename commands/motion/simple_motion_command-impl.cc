module simple_motion_command;

#ifdef __INTELLISENSE__
#include "simple_motion_command.cc"

#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#else
import <memory>;

import command;
import model;
#endif

SimpleMotionCommand::SimpleMotionCommand(Model& model, int multiplier, SimpleMotionKind kind):
    Command{model, multiplier}, kind{kind} {}

void SimpleMotionCommand::execute() {
    switch (kind) {
        case SimpleMotionKind::LEFT:
            model.getDocumentBuffer().moveCursorLeft(multiplier); break;
        case SimpleMotionKind::RIGHT:
            model.getDocumentBuffer().moveCursorRight(multiplier); break;
        case SimpleMotionKind::UP:
            model.getDocumentBuffer().moveCursorUp(multiplier); break;
        case SimpleMotionKind::DOWN:
            model.getDocumentBuffer().moveCursorDown(multiplier); break;
        case SimpleMotionKind::WORD_NEXT:
            model.getDocumentBuffer().moveCursorToStartOfNextWord(multiplier); break;
        case SimpleMotionKind::WORD_START_BEFORE_CURSOR:
            model.getDocumentBuffer().moveCursorToStartOfPrevWord(multiplier); break;
        case SimpleMotionKind::LINE_FIRST_NON_BLANK:
            model.getDocumentBuffer().moveCursorToLineFirstNonBlank(); break;
        case SimpleMotionKind::LINE_START:
            model.getDocumentBuffer().moveCursorToLineStart(); break;
        case SimpleMotionKind::LINE_END:
            model.getDocumentBuffer().moveCursorToLineEnd(); break;
        case SimpleMotionKind::MATCHING_PAREN:
            model.getDocumentBuffer().moveCursorToMatchingParen();
            break;
        case SimpleMotionKind::FIRST_LINE_START:
            model.getDocumentBuffer().moveCursorToFirstLineStart(); break;
        case SimpleMotionKind::LAST_LINE_START:
            model.getDocumentBuffer().moveCursorToLastLineStart(); break;
        case SimpleMotionKind::NONE: break;

    }
}

std::unique_ptr<Command> SimpleMotionCommand::createRepeatable(int multiplier) {
    return std::make_unique<SimpleMotionCommand>(model, multiplier, kind);
}

