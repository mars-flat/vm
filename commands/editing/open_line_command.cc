export module open_line_command;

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
 * Opens a new line and enters insert mode.
 * Modifies the buffer (undoable).
 * 
 * VIM: o, O
 */
export class OpenLineCommand final : public Command {
    bool above; // true = O (open above), false = o (open below)
public:
    OpenLineCommand(Model& model, int multiplier, bool above);

    void execute() override;
    bool newChange() const override { return true; }
    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};

