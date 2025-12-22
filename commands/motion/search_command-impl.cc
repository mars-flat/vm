module search_command;

#ifdef __INTELLISENSE__
#include "search_command.cc"

#include <memory>
#include <string>

#include "../command.cc"
#include "../../models/model.cc"
#include "../../models/document_buffer.cc"
#include "../../models/bottom_bar.cc"
#else
import <memory>;
import <string>;

import command;
import model;
import document_buffer;
import bottom_bar;
#endif

SearchCommand::SearchCommand(Model& model, int multiplier, const std::string& pattern, bool forward):
    Command{model, multiplier},
    pattern{pattern},
    forward{forward},
    useLastSearch{false},
    reverseLastDirection{false} {}

SearchCommand::SearchCommand(Model& model, int multiplier, bool reverseDirection):
    Command{model, multiplier},
    pattern{},
    forward{true},
    useLastSearch{true},
    reverseLastDirection{reverseDirection} {}

void SearchCommand::execute() {
    DocumentBuffer& buffer = model.getDocumentBuffer();
    BottomBar& bottomBar = model.getBottomBar();
    
    // For n/N commands, we need to use the last search pattern
    if (useLastSearch) {
        // Determine the actual search direction
        // n: same as last search, N: opposite of last search
        bool lastWasForward = buffer.getWasLastPatternSearchForward();
        bool actualForward = reverseLastDirection ? !lastWasForward : lastWasForward;
        
        // Try to repeat last search
        SearchResult result;
        if (reverseLastDirection) result = buffer.reverseLastPatternSearchMovement();
        else result = buffer.lastPatternSearchMovement();
        
        if (result == SearchResult::NOT_FOUND) {
            // Could be no previous search pattern or pattern not found
            bottomBar.setStatusMessage("No previous regular expression", false, true);
        } else if (result == SearchResult::FOUND_WRAPPED) {
            if (actualForward) bottomBar.setStatusMessage("search hit BOTTOM, continuing at TOP", false, false);
            else bottomBar.setStatusMessage("search hit TOP, continuing at BOTTOM", false, false);
        }
        return;
    }
    
    // Explicit pattern search (/ or ?)
    SearchResult result;
    if (forward) result = buffer.moveCursorToNextPattern(pattern, multiplier);
    else result = buffer.moveCursorToPrevPattern(pattern, multiplier);
    
    if (result == SearchResult::NOT_FOUND) {
        bottomBar.setStatusMessage("Pattern not found: " + pattern, false, true);
    } else if (result == SearchResult::FOUND_WRAPPED) {
        if (forward) bottomBar.setStatusMessage("search hit BOTTOM, continuing at TOP", false, false);
        else bottomBar.setStatusMessage("search hit TOP, continuing at BOTTOM", false, false);
    }
}

std::unique_ptr<Command> SearchCommand::createRepeatable(int multiplier) {
    if (useLastSearch) return std::make_unique<SearchCommand>(model, multiplier, reverseLastDirection);
    return std::make_unique<SearchCommand>(model, multiplier, pattern, forward);
}
