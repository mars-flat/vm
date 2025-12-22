module scroll_command;

#ifdef __INTELLISENSE__
#include "scroll_command.cc"

#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#include "../../models/document_buffer.cc"
#include "../../models/document_layout.cc"
#else
import <memory>;

import command;
import model;
import document_buffer;
import document_layout;
#endif


ScrollCommand::ScrollCommand(Model& model, int multiplier, ScrollKind kind):
    Command{model, multiplier}, kind{kind} {}

void ScrollCommand::execute() {
    DocumentLayout& layout = model.getDocumentLayout();
    DocumentBuffer& buffer = model.getDocumentBuffer();
    
    for (int i = 0; i < multiplier; ++i) {
        // Determine scroll amount in lines
        int scrollLines = 0;
        switch (kind) {
            case ScrollKind::PAGE_UP:
                scrollLines = -layout.getViewportLines();
                layout.scrollPageUp();
                break;
            case ScrollKind::PAGE_DOWN:
                scrollLines = layout.getViewportLines();
                layout.scrollPageDown();
                break;
            case ScrollKind::HALF_UP:
                scrollLines = -(layout.getViewportLines() / 2);
                layout.scrollHalfPageUp();
                break;
            case ScrollKind::HALF_DOWN:
                scrollLines = layout.getViewportLines() / 2;
                layout.scrollHalfPageDown();
                break;
        }
        
        // Move the cursor by the same amount
        if (scrollLines > 0) buffer.moveCursorDown(scrollLines);
        else if (scrollLines < 0) buffer.moveCursorUp(-scrollLines);
    }
}

std::unique_ptr<Command> ScrollCommand::createRepeatable(int multiplier) {
    return std::make_unique<ScrollCommand>(model, multiplier, kind);
}
