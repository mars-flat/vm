export module search_mode_factory;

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
 * Factory that manages search mode input (triggered by '/' or '?' in normal mode).
 * 
 * - Accumulates search pattern in a buffer
 * - Updates bottom bar with prefix "/" or "?" and buffer text as user types
 * - Returns SearchCommand when Enter is pressed
 * - Cancels and returns to normal mode when ESC is pressed
 * - On empty Enter with no previous search: shows error message
 * - On empty Enter with previous search: repeats last search
 */
export class SearchModeFactory : public CommandFactory {
    std::string buffer;
    bool complete;
    bool searchForward;  // true for /, false for ?
    
public:
    SearchModeFactory(bool forward);
    
    std::unique_ptr<Command> feed(Model& m, int key) override;
    bool isComplete() const override { return complete; }
};
