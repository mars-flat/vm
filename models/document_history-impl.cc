module document_history;


#ifdef __INTELLISENSE__
#include <stdexcept>

#include "document_history.cc"
#include "document_buffer.cc"
#else
import <stdexcept>;

import document_buffer;
#endif

DocumentHistory::DocumentHistory(DocumentBuffer& documentBuffer):
    documentBuffer{documentBuffer},
    undoStack{} {}

void DocumentHistory::saveSnapshot() {
    undoStack.emplace_back(documentBuffer.createSnapshot());
}

DocumentSnapshot DocumentHistory::popUndo() {
    if (undoStack.empty()) throw std::runtime_error("No snapshots to undo.");
    DocumentSnapshot snapshot = std::move(undoStack.back());
    undoStack.pop_back();
    return snapshot;
}

bool DocumentHistory::canUndo() const {
    return !undoStack.empty();
}

bool DocumentHistory::undo() {
    if (!canUndo()) return false;
    documentBuffer.restoreFromSnapshot(popUndo());
    return true;
}

void DocumentHistory::clearAll() {
    undoStack.clear();
}
