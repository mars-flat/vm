export module insert_text_command;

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
 * Inserts a block of text at the cursor.
 * Used for repeat (.) of insert sessions.
 * Modifies the buffer (undoable).
 */
export class InsertTextCommand final : public Command {
    std::string text;
    
public:
    InsertTextCommand(Model& model, std::string text, int multiplier = 1);

    void execute() override;
    bool newChange() const override { return true; }
    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};

