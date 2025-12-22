export module substitute_command;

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
 * Erases text and enters insert mode.
 * Modifies the buffer (undoable).
 * 
 * VIM: s, S
 * 
 * - s - erase `multiplier` chars at cursor, enter insert mode
 * - S - erase `multiplier` lines starting at cursor line, enter insert mode
 */
export class SubstituteCommand final : public Command {
    bool isLinewise;  // true = S (eraselines), false = s (erasechars)
public:
    SubstituteCommand(Model& model, int multiplier, bool isLinewise);

    void execute() override;
    bool newChange() const override { return true; }
    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};

