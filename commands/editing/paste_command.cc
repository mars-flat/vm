export module paste_command;

#ifdef __INTELLISENSE__
#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#else
import <memory>;

import command;
import model;
#endif

/**
 * Pastes clipboard content at cursor.
 * Modifies the buffer (undoable).
 * 
 * VIM: p, P
 */
export class PasteCommand final : public Command {
    bool after;  // true = p (paste after), false = P (paste before)
public:
    PasteCommand(Model& model, int multiplier, bool after);

    void execute() override;
    bool newChange() const override { return true; }
    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};
