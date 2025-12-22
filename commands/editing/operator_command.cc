export module operator_command;

#ifdef __INTELLISENSE__
#include <memory>

#include "../command.cc"
#include "../motion/simple_motion_command.cc"
#include "../../models/model.cc"
#else
import <memory>;

import command;
import simple_motion_command;
import model;
#endif

export enum class OperatorKind {
    ERASE,
    CHANGE,
    YANK,
};

/**
 * Performs an operator (erase/change/yank) with a motion.
 * Modifies the buffer (undoable).
 * 
 * VIM: d{motion}, c{motion}, y{motion}
 */
export class OperatorCommand final : public Command {
    OperatorKind opKind;
    SimpleMotionKind motion;
    bool linewise;
    
public:
    OperatorCommand(Model& model, int multiplier, OperatorKind opKind, SimpleMotionKind motion, bool linewise);

    void execute() override;
    bool newChange() const override { return true; }
    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};

