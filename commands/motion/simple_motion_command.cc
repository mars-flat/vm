export module simple_motion_command;

#ifdef __INTELLISENSE__
#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#else
import <memory>;

import command;
import model;
#endif

export enum class SimpleMotionKind {
    LEFT,
    RIGHT,
    UP,
    DOWN,
    WORD_NEXT,
    WORD_START_BEFORE_CURSOR,
    LINE_FIRST_NON_BLANK,
    LINE_START,
    LINE_END,
    MATCHING_PAREN,
    FIRST_LINE_START,
    LAST_LINE_START,
    NONE
};

/**
 * Requests a cursor movement that does not take in arguments.
 * Satisfies behavior for the following commands in `NORMAL` mode with multipliers:
 * `h j k l w b`
 * 
 * Also satisfies the following, but multipliers are no-ops:
 * `^ 0 $ % :0 :$`
 */
export class SimpleMotionCommand final: public Command {
    SimpleMotionKind kind;
public:

    SimpleMotionCommand(Model& model, int multiplier, SimpleMotionKind kind);

    void execute() override;
    
    bool newChange() const override { return false; }

    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};

