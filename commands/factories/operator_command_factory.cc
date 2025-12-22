export module operator_command_factory;

#ifdef __INTELLISENSE__
#include <memory>
#include <optional>

#include "../command.cc"
#include "../command_factory.cc"
#include "../editing/operator_command.cc"
#include "../motion/simple_motion_command.cc"
#include "../../models/model.cc"
#else
import <memory>;
import <optional>;

import command;
import command_factory;
import operator_command;
import simple_motion_command;
import model;
#endif

/**
 * Factory for operator commands (d, c, y) that require a motion argument.
 * 
 * Handles:
 * - Simple motions: dw, d$, cw, yb, etc.
 * - Linewise: dd, cc, yy
 * - Motion with multiplier: d3w, 2d3w
 * 
 * The factory parses the motion internally and creates the final command.
 */
export class OperatorCommandFactory : public CommandFactory {
    OperatorKind opKind;
    int opChar;
    int operatorMultiplier;
    
    // Internal multiplier parsing state
    std::optional<int> motionMultiplier;
    bool complete;
public:
    OperatorCommandFactory(OperatorKind kind, int opChar, int operatorMultiplier);
    
    std::unique_ptr<Command> feed(Model& m, int key) override;
    bool isComplete() const override { return complete; }
};

