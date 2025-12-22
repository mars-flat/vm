module;
export module document_history;

#ifdef __INTELLISENSE__
#include <string>
#include <vector>
#include <optional>

#include "../core/position.cc"
#include "document_buffer.cc"
#else
import <string>;
import <vector>;
import <optional>;

import position;
import document_buffer;
#endif

/**
 * This class manages the undo history for a DocumentBuffer using the Memento pattern.
 * 
 * The DocumentHistory maintains a stack of DocumentSnapshots,
 * each representing the state of the document at a certain point in time.
 * 
 * When an edit is made, a snapshot of the current state should be saved
 * to the undo stack BEFORE applying the edit.
 * 
 * When an undo is requested, the last snapshot is popped from the stack
 * and the document is restored to that state.
 */
export class DocumentHistory {
    DocumentBuffer& documentBuffer;
    std::vector<DocumentSnapshot> undoStack;

    
    DocumentSnapshot popUndo();
public:
    explicit DocumentHistory(DocumentBuffer& documentBuffer);

    /**
     * Saves the current document state to the undo stack.
     * Should be called BEFORE making any edits to the document.
     */
    void saveSnapshot();

    /**
     * Returns true if there is at least one undo snapshot available.
     */
    bool canUndo() const;

    /**
     * Undoes the last edit by restoring the previous document state.
     * Returns true if undo was successful, false if nothing to undo.
     */
    bool undo();

    void clearAll();
};
