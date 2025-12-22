export module repeat_find_char_command;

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
 * Repeats the last character find (f/F) command in the same direction.
 * Satisfies behavior for `;` command in NORMAL mode.
 */
export class RepeatFindCharCommand final : public Command {
public:
    RepeatFindCharCommand(Model& model, int multiplier);

    void execute() override;
    
    bool newChange() const override { return false; }

    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};
