module insert_session_end_command;

#ifdef __INTELLISENSE__
#include "insert_session_end_command.cc"

#include <memory>
#include <string>
#include <optional>

#include "../command.cc"
#include "insert_text_command.cc"
#include "../../models/model.cc"
#else
import <memory>;
import <string>;
import <optional>;

import command;
import insert_text_command;
import model;
#endif

InsertSessionEndCommand::InsertSessionEndCommand(
    Model& model, 
    std::string insertedText,
    std::optional<CursorMove> cursorMove
):
    Command{model, 1}, 
    insertedText{std::move(insertedText)},
    cursorMove{cursorMove} {}

void InsertSessionEndCommand::execute() {
    if (!cursorMove) { // ESC - exit insert mode
        // clear bottom bar
        model.getBottomBar().reset();
        model.getDocumentBuffer().moveCursorLeft();
        model.setMode(Mode::NORMAL);
    } else { // Arrow key - stay in insert mode, move cursor
        switch (cursorMove.value()) {
            case CursorMove::LEFT: model.getDocumentBuffer().moveCursorLeft(); break;
            case CursorMove::RIGHT: model.getDocumentBuffer().moveCursorRight(); break;
            case CursorMove::UP: model.getDocumentBuffer().moveCursorUp(); break;
            case CursorMove::DOWN: model.getDocumentBuffer().moveCursorDown(); break;
        }
    }
}

std::unique_ptr<Command> InsertSessionEndCommand::createRepeatable(int multiplier) {
    // For repeat (.), we want to insert the text, not just end the session
    // So we return a new InsertTextCommand with the given multiplier
    return std::make_unique<InsertTextCommand>(model, insertedText, multiplier);
}
