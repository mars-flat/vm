export module insert_session_end_command;

#ifdef __INTELLISENSE__
#include <memory>
#include <string>
#include <optional>

#include "../command.cc"
#include "../../models/model.cc"
#else
import <memory>;
import <string>;
import <optional>;

import command;
import model;
#endif

/**
 * Cursor movement direction for arrow keys in insert mode.
 */
export enum class CursorMove {
    LEFT,
    RIGHT,
    UP,
    DOWN,
};

/**
 * Ends an insert session.
 * 
 * - If cursorMove is nullopt: exit to NORMAL mode (ESC was pressed)
 * - If cursorMove has value: stay in INSERT mode, move cursor (arrow key)
 * 
 * Stores inserted text for repeat (.).
 * createRepeatable() returns an InsertTextCommand.
 */
export class InsertSessionEndCommand final : public Command {
    std::string insertedText;
    std::optional<CursorMove> cursorMove;
    
public:
    InsertSessionEndCommand(Model& model, std::string insertedText,
        std::optional<CursorMove> cursorMove = std::nullopt);

    void execute() override;
    bool newChange() const override { return true; }

    /**
     * The factory should have already saved an undo snapshot
     * if it needed to.
     */
    bool pushToUndoStack() const override { return false; }
    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};
