export module command;

#ifdef __INTELLISENSE__
#include <memory>

#include "../models/model.cc"
#else
import <memory>;

import model;
#endif



export class Command {
protected:
    Model& model;
    int multiplier;
public:
    Command(Model& model, int multiplier): model{model}, multiplier{multiplier} {}
    virtual ~Command() = default;

    virtual void execute() = 0;

    /**
     * Indicates whether the command is a new change to the text buffer.
     * If so, the command is saved to lastChange for repeat (.).
     * 
     * Also indicates whether an undo snapshot should be taken, unless
     * overridden by pushToUndoStack().
     * 
     * If this returns false, the command cannot be repeated.
     */
    virtual bool newChange() const = 0;

    /**
     * If true, the command handles its own undo snapshot.
     * CommandInvoker will NOT automatically save a snapshot.
     * 
     * Essentially overrides newChange() behavior for undo snapshotting.
     * 
     * Default is true.
     */
    virtual bool pushToUndoStack() const { return true; }

    /**
     * Creates a version of this command suitable for repeat (.).
     * May differ from an exact clone (e.g., InsertSessionEndCommand
     * returns a version that will actually execute on repeat).
     * 
     * @param multiplier The repeat count (e.g., 4. means multiplier=4).
     *                   The returned command should execute that many times
     *                   as a single undo unit.
     */
    virtual std::unique_ptr<Command> createRepeatable(int multiplier) = 0;
    virtual std::unique_ptr<Command> createRepeatable() { return createRepeatable(1); }
};
