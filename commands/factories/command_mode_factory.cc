export module command_mode_factory;

#ifdef __INTELLISENSE__
#include <memory>
#include <string>

#include "../command.cc"
#include "../command_factory.cc"
#include "../../models/model.cc"
#else
import <memory>;
import <string>;

import command;
import command_factory;
import model;
#endif

/**
 * Factory that manages command mode input (triggered by ':' in normal mode).
 * 
 * - Accumulates characters in a buffer
 * - Updates bottom bar with prefix ":" and buffer text as user types
 * - Returns command when Enter is pressed
 * - Cancels and returns to normal mode when ESC is pressed
 */
export class CommandModeFactory : public CommandFactory {
    std::string buffer;
    bool complete;
    
public:
    CommandModeFactory();
    std::unique_ptr<Command> feed(Model& m, int key) override;
    bool isComplete() const override { return complete; }
};
