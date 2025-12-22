export module go_to_line_command;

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
 * Moves the cursor to a specific line number.
 * 
 * Satisfies: :0, :$, :{line-number}
 */
export class GoToLineCommand final : public Command {
    int lineNum;
public:
    GoToLineCommand(Model& model, int lineNum);

    void execute() override;
    bool newChange() const override { return false; }
    bool pushToUndoStack() const override { return false; }
    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};
