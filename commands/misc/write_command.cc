export module write_command;

#ifdef __INTELLISENSE__
#include <memory>
#include <string>

#include "../command.cc"
#include "../../models/model.cc"
#else
import <memory>;
import <string>;

import command;
import model;
#endif

/**
 * Writes the current buffer to the file.
 * 
 * VIM: :w {optional filename}
 */
export class WriteCommand final : public Command {
    std::string outputFileName;
public:
    // :w (uses existing filename)
    explicit WriteCommand(Model& model);
    
    // :w {filename} (does not change current filename)
    WriteCommand(Model& model, std::string outputFileName);


    void execute() override;
    bool newChange() const override { return false; }
    bool pushToUndoStack() const override { return false; }
    std::unique_ptr<Command> createRepeatable(int) override;
};
