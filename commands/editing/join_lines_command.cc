export module join_lines_command;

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
 * Joins the current line with the next (multiplier - 1) lines with space normalization.
 * Modifies the buffer (undoable).
 * 
 * VIM: J
 */
export class JoinLinesCommand final : public Command {
public:
    JoinLinesCommand(Model& model, int multiplier);

    void execute() override;
    bool newChange() const override { return true; }
    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};
