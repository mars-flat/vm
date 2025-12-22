module;
export module command_factory;

#ifdef __INTELLISENSE__
#include <memory>

#include "../commands/command.cc"
#include "../models/model.cc"
#else
import <memory>;

import command;
import model;
#endif


/**
 * Abstract factory that creates `Command` instances.
 * 
 * The factory accumulates input via `feed()` and may return
 * commands immediately or after multiple key presses.
 * 
 * `isComplete()` indicates when the factory has finished its job
 * and the parser should reset to accept new commands.
 */
export class CommandFactory {
public:
    virtual ~CommandFactory() = default;
    
    /**
     * Feeds a key to the factory.
     * Returns a command to execute immediately, or nullptr if no command yet.
     */
    virtual std::unique_ptr<Command> feed(Model& m, int key) = 0;
    
    /**
     * Returns true when the factory has completed its job
     * and the parser should reset to accept new commands.
     */
    virtual bool isComplete() const = 0;
};
