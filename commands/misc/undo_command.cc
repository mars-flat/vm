export module undo_command;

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
 * Undoes the last change to the buffer.
 * NOT a new change (doesn't create an undo point itself).
 * 
 * VIM: u
 */
export class UndoCommand final : public Command {
public:
    UndoCommand(Model& model, int multiplier);

    void execute() override;
    bool newChange() const override { return false; }
    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};

