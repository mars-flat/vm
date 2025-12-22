export module write_quit_command;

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
 * Writes the current buffer to the file and then quits.
 * 
 * Satisfies: :wq
 */
export class WriteQuitCommand final : public Command {
public:
    WriteQuitCommand(Model& model);

    void execute() override;
    bool newChange() const override { return false; }
    bool pushToUndoStack() const override { return false; }
    std::unique_ptr<Command> createRepeatable(int) override;
};
