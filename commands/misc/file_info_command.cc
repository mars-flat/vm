export module file_info_command;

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
 * Displays file info in the bottom bar.
 * 
 * VIM: Ctrl+g
 */
export class FileInfoCommand final : public Command {
public:
    explicit FileInfoCommand(Model& model);

    void execute() override;
    bool newChange() const override { return false; }
    bool pushToUndoStack() const override { return false; }
    std::unique_ptr<Command> createRepeatable(int) override;
};
