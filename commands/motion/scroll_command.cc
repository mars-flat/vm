export module scroll_command;

#ifdef __INTELLISENSE__
#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#else
import <memory>;

import command;
import model;
#endif

export enum class ScrollKind {
    PAGE_UP,    // Ctrl+B
    PAGE_DOWN,  // Ctrl+F
    HALF_UP,    // Ctrl+U
    HALF_DOWN,  // Ctrl+D
};

/**
 * Scrolls the viewport without changing cursor position.
 * Does not modify the buffer.
 * 
 * Satisfies: Ctrl+B, Ctrl+F, Ctrl+U, Ctrl+D
 */
export class ScrollCommand final : public Command {
    ScrollKind kind;
public:
    ScrollCommand(Model& model, int multiplier, ScrollKind kind);

    void execute() override;
    bool newChange() const override { return false; }
    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};
