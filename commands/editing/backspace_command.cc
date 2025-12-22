export module backspace_command;

#ifdef __INTELLISENSE__
#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#include "../../core/position.cc"
#else
import <memory>;

import command;
import model;
import position;
#endif

/**
 * Erases the character before the cursor (backspace).
 * NOT a new change (individual backspaces don't create undo points).
 * 
 * Used during insert mode for backspace key.
 * 
 * Assumption is that the model is in INSERT mode when this command is executed.
 */
export class BackspaceCommand final : public Command {
public:
    BackspaceCommand(Model& model);

    void execute() override;
    bool newChange() const override { return false; }
    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};
