export module insert_mode_factory;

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
 * Factory that manages an insert mode session.
 * 
 * - Saves undo snapshot at the START of the session (before first char)
 * - Returns InsertSessionEndCommand when ESC is pressed
 * - Tracks all inserted text for repeat (.)
 */
export class InsertModeFactory : public CommandFactory {
    std::string insertedText;
    bool initialSnapshotSaved;
    bool complete;
    
public:
    InsertModeFactory();
    std::unique_ptr<Command> feed(Model& m, int key) override;
    bool isComplete() const override { return complete; }
};
