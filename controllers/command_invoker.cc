export module command_invoker;

#ifdef __INTELLISENSE__
#include <memory>

#include "command.cc"
#include "../models/model.cc"
#else
import <memory>;

import command;
import model;
#endif

/**
 * Invokes commands and manages repeating the last change command.
 * Takes ownership of the command it is about to execute, then runs
 * comand->execute.
 * 
 * This invoker may also create undo snapshots
 * and store the last change command for repeating.
 */
export class CommandInvoker {
    Model& model;
    std::unique_ptr<Command> lastChange;

public:
    CommandInvoker(Model& model);

    void runCommand(std::unique_ptr<Command> cmd);
    
    /**
     * Repeats the last change `count` times.
     * Used by the '.' command.
     */
    void repeatLast(int count = 1);
};
