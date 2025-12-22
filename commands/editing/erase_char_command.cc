export module erase_char_command;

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
 * Erases character(s) at or before cursor while staying in normal mode.
 * Modifies the buffer (undoable).
 * 
 * VIM: x, X
 * 
 * - x - erase `multiplier` chars starting at cursor (or until end of line)
 * - X - erase `multiplier` chars before cursor (no-op if at column 0)
 */
export class EraseCharCommand final : public Command {
    bool forward; // true = x (erase at cursor going fw), false = X (erase before cursor going bw)
public:
    EraseCharCommand(Model& model, int multiplier, bool forward);

    void execute() override;
    bool newChange() const override { return true; }
    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};
