export module search_command;

#ifdef __INTELLISENSE__
#include <memory>
#include <string>

#include "../command.cc"
#include "../../models/model.cc"
#else
import <memory>;
import <string>;

import command;
import model;
#endif

/**
 * Executes a pattern search in the document.
 * 
 * Satisfies behavior for:
 * - /pattern (forward search)
 * - ?pattern (backward search)
 * - n (repeat last search in same direction)
 * - N (repeat last search in opposite direction)
 * 
 * Shows "E486: Pattern not found: {pattern}" if no match found.
 * Shows "E35: No previous regular expression" if no previous search exists.
 */
export class SearchCommand final : public Command {
    std::string pattern;
    bool forward;       // true for forward search, false for backward
    bool useLastSearch; // true for n/N commands (use stored pattern)
    bool reverseLastDirection; // true for N command
public:
    /**
     * Constructor for explicit pattern search (/ or ?).
     */
    SearchCommand(Model& model, int multiplier, const std::string& pattern, bool forward);
    
    /**
     * Constructor for repeat search (n or N).
     * @param reverseDirection If true, search in opposite direction of last search (N command)
     */
    SearchCommand(Model& model, int multiplier, bool reverseDirection);

    void execute() override;
    
    bool newChange() const override { return false; }

    std::unique_ptr<Command> createRepeatable(int multiplier) override;
};
