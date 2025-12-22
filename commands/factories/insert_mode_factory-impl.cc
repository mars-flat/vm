module insert_mode_factory;

#ifdef __INTELLISENSE__
#include "insert_mode_factory.cc"

#include <memory>
#include <string>

#include "../command.cc"
#include "../command_factory.cc"
#include "../editing/backspace_command.cc"
#include "../editing/insert_session_end_command.cc"
#include "../../models/model.cc"
#else
import <memory>;
import <string>;

import command;
import command_factory;
import backspace_command;
import insert_session_end_command;
import model;
#endif

#include <ncurses.h>

InsertModeFactory::InsertModeFactory():
    insertedText{},
    initialSnapshotSaved{false},
    complete{false} {}

std::unique_ptr<Command> InsertModeFactory::feed(Model& model, int key) {
    // ESC - end insert mode
    if (key == 27) {
        complete = true;
        return std::make_unique<InsertSessionEndCommand>(model, insertedText);
    }
    
    // Arrow keys - end undo session, move cursor, stay in insert mode
    if (key == KEY_LEFT) {
        complete = true;
        return std::make_unique<InsertSessionEndCommand>(model, insertedText, CursorMove::LEFT);
    }
    if (key == KEY_RIGHT) {
        complete = true;
        return std::make_unique<InsertSessionEndCommand>(model, insertedText, CursorMove::RIGHT);
    }
    if (key == KEY_UP) {
        complete = true;
        return std::make_unique<InsertSessionEndCommand>(model, insertedText, CursorMove::UP);
    }
    if (key == KEY_DOWN) {
        complete = true;
        return std::make_unique<InsertSessionEndCommand>(model, insertedText, CursorMove::DOWN);
    }
    
    /**
     * Characters that may modify the buffer.
     * 
     * Below this point, we should have encountered a character that
     * modifies the buffer, hence we save the undo snapshot. Had we done this before,
     * it would have unnecessarily created multiple snapshots.
     * 
     * Entering and immediately leaving insert mode without typing any characters
     * should NOT create an undo snapshot.
     */

    if (!initialSnapshotSaved) {
        model.getDocumentHistory().saveSnapshot();
        initialSnapshotSaved = true;
    }

    // Backspace
    if (key == KEY_BACKSPACE || key == 127) {
        // Check if we should remove a soft tab (4 spaces) from insertedText
        int removeCount = 1;
        if (insertedText.size() >= 4) {
            bool lastFourAreSpaces = true;
            for (size_t i = insertedText.size() - 4; i < insertedText.size(); ++i) {
                if (insertedText.at(i) != ' ') {
                    lastFourAreSpaces = false;
                    break;
                }
            }
            if (lastFourAreSpaces) removeCount = 4;
        }
        for (int i = 0; i < removeCount && !insertedText.empty(); ++i) insertedText.pop_back();
        return std::make_unique<BackspaceCommand>(model);
    }
    
    // Newline
    else if (key == '\n' || key == KEY_ENTER) {
        insertedText += '\n';
        model.getDocumentBuffer().insertTextAtCursor(std::string(1, '\n'));
    }
    
    // use 4 spaces (soft tab)
    else if (key == '\t') {
        // use 4 spaces
        insertedText += "    ";
        for (int i = 0; i < 4; ++i) model.getDocumentBuffer().insertTextAtCursor(std::string(1, ' '));
    }
    
    // Any printable ASCII character (32 to 126)
    else if (key >= 32 && key <= 126) {
        insertedText += static_cast<char>(key);
        model.getDocumentBuffer().insertTextAtCursor(std::string(1, static_cast<char>(key)));
    }

    // keys to be inserted do not result in a command
    // Unhandled characters should do nothing
    return nullptr;
}
