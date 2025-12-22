export module mode_change_command;

#ifdef __INTELLISENSE__
#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#else
import <memory>;

import command;
import model;
#endif

export enum class ModeKind {
    NORMAL_MODE,         // ESC - return to normal mode
    INSERT_CHAR_BEFORE,  // i
    INSERT_CHAR_AFTER,   // a
    INSERT_START_OF_LINE,// I
    INSERT_END_OF_LINE,  // A
    REPLACE_MODE,        // R
    COMMAND_MODE,        // :
    SEARCH_FORWARD,     // /
    SEARCH_BACKWARD     // ?
};

/**
 * Requests a pure mode change (no buffer modification).
 * May move cursor.
 * 
 * VIM: i, I, a, A, R, :, ESC
 * Does NOT satisfy: o, O, s, S (those modify the buffer)
 */
export class ModeChangeCommand final : public Command {
    ModeKind kind;
public:
    ModeChangeCommand(Model& model, ModeKind kind);

    void execute() override;
    bool newChange() const override { return false; }
    std::unique_ptr<Command> createRepeatable(int) override;
};
