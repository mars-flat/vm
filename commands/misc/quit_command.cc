export module quit_command;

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
 * Quits the application if there are no unsaved changes.
 * 
 * VIM: :q
 */
export class QuitCommand final : public Command {
    bool force;
public:
    QuitCommand(Model& model, bool force);

    void execute() override;
    bool newChange() const override { return false; }
    bool pushToUndoStack() const override { return false; }
    std::unique_ptr<Command> createRepeatable(int) override;
};
