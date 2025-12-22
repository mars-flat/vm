module;
export module document_buffer;

#ifdef __INTELLISENSE__
#include <string>
#include <vector>
#include <optional>
#include <algorithm>

#include "../core/mode.cc"
#include "../core/position.cc"
#else
import <string>;
import <vector>;
import <optional>;
import <algorithm>;

import mode;
import position;
#endif

export enum class SearchResult {
    NOT_FOUND,
    FOUND_WRAPPED,
    FOUND
};


export struct DocumentSnapshot {
    std::vector<std::string> buffer;
    Position cursor;
};


/**
 * The document buffer is a core component of the Model
 * that contains the actual buffer. 
 * 
 * The DocumentBuffer exposes various operations on the buffer
 * that are used by commands to manipulate the text.
 * 
 * The DocumentBuffer also tracks the cursor position,
 * the current mode, and other state related to searches and clipboard.
 * 
 * FUTURE: In the future, it may be cleaner to break up
 * certain functionalities (like search state) into separate classes
 */
export class DocumentBuffer {
    std::vector<std::string> buffer;

    Position documentCursor;

    Mode mode;

    bool hasUnsavedEdits;

    bool wasLastCharSearchForward;
    std::optional<char> lastCharSearch;

    bool wasLastPatternSearchForward;
    std::optional<std::string> lastPatternSearch;

    std::optional<std::string> clipboard;
    bool wasLastYankLinewise;

    std::optional<int> verticalMovementStartColumn;


public:
    DocumentBuffer();

    /* --- field getters/setters --- */ 

    const std::vector<std::string>& getBuffer() const;
    std::string toString() const;
    int getLineCount() const;
    int getLineLength(int lineNum) const;

    Position getCursor() const;
    bool getHasUnsavedEdits() const;

    void setHasUnsavedEdits(bool value);

    Mode getMode() const noexcept;
    void setMode(Mode mode_enum);
    
    bool getWasLastPatternSearchForward() const noexcept;
    
    void setClipboard(const std::string& text, bool linewise);
    std::optional<std::string> getClipboard() const;
    bool getWasLastYankLinewise() const noexcept;
    
    void validateCursorPosition() const;
    void clampCursorOnEditModeExit();
    
    /* --- position calculators relative to current cursor position --- */
    
    Position left(int count) const;
    Position right(int count) const;
    Position up(int count) const;
    Position down(int count) const;

    Position startOfNextWord(int count) const;

    /**
     * Cursor location of the start of the first word
     * that is before the current cursor's column position.
     */
    Position startOfPrevWord(int count) const;

    Position lineFirstNonBlank() const;
    Position lineStart() const;
    Position lineEnd() const;
    Position matchingParen() const;
    Position firstLineStart() const;
    Position lastLineStart() const;

    std::optional<Position> charOnLine(char c, bool forward, int count) const;
    std::optional<Position> lastCharSearchMovement(int count) const;
    std::optional<Position> nextPattern(const std::string& pattern, bool forward) const;
    Position startOfLine(int lineNum) const;

    /* --- cursor modifiers relative to current cursor position --- */

    void moveCursorLeft(int multiplier = 1);
    void moveCursorRight(int multiplier = 1);
    void moveCursorUp(int multiplier = 1);
    void moveCursorDown(int multiplier = 1);

    void moveCursorToStartOfNextWord(int multiplier = 1);
    void moveCursorToStartOfPrevWord(int multiplier = 1);

    void moveCursorToLineFirstNonBlank();
    void moveCursorToLineStart();
    void moveCursorToLineEnd();
    void moveCursorToMatchingParen();
    void moveCursorToFirstLineStart();
    void moveCursorToLastLineStart();

    bool moveCursorToNextCharOnLine(char c, int multiplier = 1);
    bool moveCursorToPrevCharOnLine(char c, int multiplier = 1);
    bool repeatLastCharSearchMovement(int multiplier);

    SearchResult moveCursorToNextPattern(const std::string& pattern, int multiplier = 1);
    SearchResult moveCursorToPrevPattern(const std::string& pattern, int multiplier = 1);
    SearchResult lastPatternSearchMovement();
    SearchResult reverseLastPatternSearchMovement();

    void moveCursorToStartOfLine(int lineNum);
    
    /* --- text buffer modification --- */ 

    /**
     * Inserts into buffer the content given by `text`.
     * Newlines will create a new string in buffer.
     * Cursor position (col) represents a gap index (0..len), where len is one-past the last character.
     * After insertion, cursor ends up at the gap after the last inserted character.
     * 
     * @param text The text. Lines should be separated by `\n`.
     */
    void insertTextAtCursor(std::string_view text);
    
    bool replaceTextStartingAtCursor(std::string_view text);

    void joinCursorLineWithNextLine();
    void joinCursorLineWithPreviousLine();
    void joinLinesWithSpaceNormalization(int count);

    std::string eraseRange(Range r);
    std::string yankRange(Range r);

    /* --- undo functionality --- */

    /**
     * Creates a snapshot of the current document state.
     * Used by DocumentHistory (the Caretaker) for undo/redo.
     */
    DocumentSnapshot createSnapshot() const;

    /**
     * Restores the document state from a snapshot.
     * Used when performing undo/redo operations.
     */
    void restoreFromSnapshot(const DocumentSnapshot& snapshot);
};
