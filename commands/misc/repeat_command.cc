export module repeat_command;

#ifdef __INTELLISENSE__
#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#include "../../controllers/command_invoker.cc"
#else
import <memory>;

import command;
import model;
import command_invoker;
#endif

/**
 * Repeats the last change command.
 * NOT a new change itself (the repeated command handles that).
 * 
 * VIM: .
 */
export class RepeatCommand final : public Command {
    CommandInvoker& invoker;
public:
    RepeatCommand(Model& model, int multiplier, CommandInvoker& invoker);

    void execute() override;
    bool newChange() const override { return false; }
    std::unique_ptr<Command> createRepeatable(int) override;
};

