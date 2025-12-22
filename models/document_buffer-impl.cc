module document_buffer;

#ifdef __INTELLISENSE__
#include "document_buffer.cc"

#include <cctype>
#include <string>
#include <vector>
#include <optional>
#include <algorithm>
#include <stdexcept>

#include "../core/mode.cc"
#include "../core/position.cc"
#else
import <cctype>;
import <string>;
import <vector>;
import <optional>;
import <algorithm>;
import <stdexcept>;

import mode;
import position;
#endif

DocumentBuffer::DocumentBuffer():
    buffer{""}, // construct a vector with a single empty string
    documentCursor{0, 0},
    mode{Mode::NORMAL},
    hasUnsavedEdits{false},
    wasLastCharSearchForward{false},
    lastCharSearch{std::nullopt},
    wasLastPatternSearchForward{false},
    lastPatternSearch{std::nullopt},
    clipboard{std::nullopt},
    wasLastYankLinewise{false},
    verticalMovementStartColumn{std::nullopt} {}

/* --- field getters/setters --- */

const std::vector<std::string>& DocumentBuffer::getBuffer() const {
    return buffer;
}

std::string DocumentBuffer::toString() const {
    std::string result;
    int lines = getLineCount();
    for (int i = 0; i < lines; ++i) {
        result += buffer.at(i);
        if (i < lines - 1) result += '\n';
    }
    return result;
}

int DocumentBuffer::getLineCount() const {
    return static_cast<int>(buffer.size());
}

int DocumentBuffer::getLineLength(int lineNum) const {
    return static_cast<int>(buffer.at(lineNum).size());
}

Position DocumentBuffer::getCursor() const {
    return documentCursor;
}

bool DocumentBuffer::getHasUnsavedEdits() const {
    return hasUnsavedEdits;
}

void DocumentBuffer::setHasUnsavedEdits(bool value) {
    hasUnsavedEdits = value;
}

Mode DocumentBuffer::getMode() const noexcept {
    return mode;
}

void DocumentBuffer::setMode(Mode mode_enum) {
    Mode oldMode = mode;
    mode = mode_enum;
    // If leaving INSERT/REPLACE mode, clamp cursor position
    if ((oldMode == Mode::INSERT || oldMode == Mode::REPLACE) && 
        (mode != Mode::INSERT && mode != Mode::REPLACE)) {
        clampCursorOnEditModeExit();
    }
}

bool DocumentBuffer::getWasLastPatternSearchForward() const noexcept {
    return wasLastPatternSearchForward;
}

void DocumentBuffer::setClipboard(const std::string& text, bool linewise) {
    clipboard = text;
    wasLastYankLinewise = linewise;
}

std::optional<std::string> DocumentBuffer::getClipboard() const {
    return clipboard;
}

bool DocumentBuffer::getWasLastYankLinewise() const noexcept {
    return wasLastYankLinewise;
}

void DocumentBuffer::validateCursorPosition() const {
    auto [line, col] = documentCursor;
    int len = getLineLength(line);
    
    if (len == 0) {
        if (col != 0) {
            throw std::runtime_error("Cursor on empty line must be at column 0");
        }
    } else {
        bool allowOnePast = (mode == Mode::INSERT || mode == Mode::REPLACE);
        int maxCol = allowOnePast ? len : len - 1;
        if (col < 0 || col > maxCol) {
            throw std::runtime_error("Cursor position out of bounds");
        }
    }
}

void DocumentBuffer::clampCursorOnEditModeExit() {
    auto [line, col] = documentCursor;
    int len = getLineLength(line);
    
    // Only clamp if line is non-empty and cursor is one-past
    if (len > 0 && col == len) {
        documentCursor.col = len - 1;
    }
}

/* --- position calculators relative to current cursor position --- */

Position DocumentBuffer::left(int count) const {
    if (count < 0) throw std::invalid_argument{"Invalid argument: count cannot be negative"};
    if (count == 0) return documentCursor;

    auto [line, col] = documentCursor;

    return Position{line, std::max(0, col - count)};
}

Position DocumentBuffer::right(int count) const {
    if (count < 0) throw std::invalid_argument{"Invalid argument: count cannot be negative"};
    if (count == 0) return documentCursor;

    auto [line, col] = documentCursor;
    int len = getLineLength(line);
    
    bool allowOnePast = (mode == Mode::INSERT || mode == Mode::REPLACE);
    int maxCol = allowOnePast ? len : len - 1;

    int newCol = std::max(0, std::min(maxCol, col + count));

    return Position{line, newCol};
}

Position DocumentBuffer::up(int count) const {
    if (count < 0) throw std::invalid_argument{"Invalid argument: count cannot be negative"};
    if (count == 0) return documentCursor;

    auto [line, col] = documentCursor;

    int newLine = std::max(0, line - count);
    int newLineLen = getLineLength(newLine);

    // use stored column if available
    int startColumn = verticalMovementStartColumn.value_or(col);
    int newCol = std::max(0, std::min(startColumn, newLineLen - 1));

    return Position{newLine, newCol};
}

Position DocumentBuffer::down(int count) const {
    if (count < 0) throw std::invalid_argument{"Invalid argument: count cannot be negative"};
    if (count == 0) return documentCursor;

    auto [line, col] = documentCursor;

    int newLine = std::min(getLineCount() - 1, line + count);
    int newLineLen = getLineLength(newLine);

    // use stored column if available
    int startColumn = verticalMovementStartColumn.value_or(col);
    int newCol = std::max(0, std::min(startColumn, newLineLen - 1));

    return Position{newLine, newCol};
}

Position DocumentBuffer::startOfNextWord(int count) const {
    Position currentPos = documentCursor;
    for (int n = 0; n < count; ++n) {
        int lines = getLineCount();
        auto [startLine, startCol] = currentPos;
        bool found = false;

        for (int line = startLine; line < lines && !found; ++line) {
            const std::string& lineOfText = buffer.at(line);
            int lineLen = lineOfText.size();

            // empty line case
            if (lineLen == 0) {
                if (line > startLine) { currentPos = Position{line, 0}; found = true; }
                else continue;
            }

            // get the column to start searching from
            int col = 0;
            if (line == startLine) {
                // must start after the current position
                col = startCol + 1;
                if (col >= lineLen) continue;
            }

            for (int i = col; i < lineLen && !found; ++i) {
                if (!std::isspace(lineOfText.at(i))) {

                    /**
                     * The character is the start of the word
                     * if either it is at the beginning of the line
                     * or the character before it is a whitespace
                     */
                    if (i == 0 || std::isspace(lineOfText.at(i - 1))) {
                        currentPos = Position{line, i};
                        found = true;
                    }
                }
            }
        }
        if (!found) break;
    }
    return currentPos;
}

Position DocumentBuffer::startOfPrevWord(int count) const {
    Position currentPos = documentCursor;
    for (int n = 0; n < count; ++n) {
        auto [startLine, startCol] = currentPos;
        bool found = false;

        for (int line = startLine; line >= 0 && !found; --line) {
            const std::string& lineOfText = buffer.at(line);
            int lineLen = lineOfText.size();

            // empty line case
            if (lineLen == 0) {
                if (line < startLine) { currentPos = Position{line, 0}; found = true; }
                else continue;
            }

            // get the column to start searching from
            int col = lineLen - 1;
            if (line == startLine) {
                // must start before the current position
                col = startCol - 1;
                if (col < 0) continue;
            }

            for (int i = col; i >= 0 && !found; --i) {
                if (!std::isspace(lineOfText.at(i))) {

                    /**
                     * The character is the start of the word
                     * if either it is at the beginning of the line
                     * or the character before it is a whitespace
                     */
                    if (i == 0 || std::isspace(lineOfText.at(i - 1))) {
                        currentPos = Position{line, i};
                        found = true;
                    }
                }
            }
        }
        if (!found) break;
    }
    return currentPos;
}

Position DocumentBuffer::lineFirstNonBlank() const {
    int line = documentCursor.line;
    const std::string& lineOfText = buffer.at(line);
    int lineLen = lineOfText.size();

    for (int i = 0; i < lineLen; ++i) {
        if (!std::isspace(lineOfText.at(i))) {
            return Position{line, i};
        }
    }
    // line is all blank, default to column 0
    return Position{line, 0};
}

Position DocumentBuffer::lineStart() const {
    return Position{documentCursor.line, 0};
}

Position DocumentBuffer::lineEnd() const {
    int line = documentCursor.line;
    int lineLen = getLineLength(line);
    return Position{line, std::max(0, lineLen - 1)};
}

Position DocumentBuffer::matchingParen() const {
    int lines = getLineCount();
    auto [startLine, startCol] = documentCursor;
    
    // If the line is empty, return current position
    if (getLineLength(startLine) == 0) return documentCursor;
    
    char currentChar = buffer.at(startLine).at(startCol);
    
    char targetChar;
    bool isOpen;
    
    switch (currentChar) {
        case '(': targetChar = ')'; isOpen = true;  break;
        case '[': targetChar = ']'; isOpen = true;  break;
        case '{': targetChar = '}'; isOpen = true;  break;
        case ')': targetChar = '('; isOpen = false; break;
        case ']': targetChar = '['; isOpen = false; break;
        case '}': targetChar = '{'; isOpen = false; break;

        // not on a bracket
        default: return documentCursor;
    }
    
    int depth = 1;
    if (isOpen) {
        // Search forward for matching bracket
        for (int line = startLine; line < lines; ++line) {
            const std::string& lineOfText = buffer.at(line);
            int lineLen = lineOfText.size();
            
            // start after initial position on first line, 0 on subsequent lines
            int col = (line == startLine) ? startCol + 1 : 0;
            
            for (int i = col; i < lineLen; ++i) {
                char c = lineOfText.at(i);
                if (c == currentChar) ++depth;
                else if (c == targetChar) {
                    --depth;
                    if (depth == 0) return Position{line, i};
                }
            }
        }
    } else {
        // Search backward for matching bracket
        for (int line = startLine; line >= 0; --line) {
            const std::string& lineOfText = buffer.at(line);
            int lineLen = lineOfText.size();
            
            // start before initial position on first line, end of line on subsequent lines
            int col = (line == startLine) ? startCol - 1 : lineLen - 1;
            
            for (int i = col; i >= 0; --i) {
                char c = lineOfText.at(i);
                if (c == currentChar) ++depth;
                else if (c == targetChar) {
                    --depth;
                    if (depth == 0) return Position{line, i};
                }
            }
        }
    }
    
    // No matching bracket found, return current position
    return documentCursor;
}

Position DocumentBuffer::firstLineStart() const {
    return Position{0, 0};
}

Position DocumentBuffer::lastLineStart() const {
    int lastLine = getLineCount() - 1;
    return Position{lastLine, 0};
}

std::optional<Position> DocumentBuffer::charOnLine(char c, bool forward, int count) const {
    Position currentPos = documentCursor;
    for (int n = 0; n < count; ++n) {
        auto [line, startCol] = currentPos;

        const std::string& lineOfText = buffer.at(line);
        int lineLen = lineOfText.size();

        std::optional<Position> found = std::nullopt;
        if (forward) {
            for (int i = startCol + 1; i < lineLen; ++i) {
                if (lineOfText.at(i) == c) {
                    found = Position{line, i};
                    break;
                }
            }
        } else {
            for (int i = startCol - 1; i >= 0; --i) {
                if (lineOfText.at(i) == c) {
                    found = Position{line, i};
                    break;
                }
            }
        }
        if (!found) return std::nullopt;
        currentPos = found.value();
    }
    return currentPos;
}

std::optional<Position> DocumentBuffer::lastCharSearchMovement(int multiplier) const {
    if (!lastCharSearch.has_value()) return std::nullopt;
    return charOnLine(lastCharSearch.value(), wasLastCharSearchForward, multiplier);
}

std::optional<Position> DocumentBuffer::nextPattern(const std::string& pattern, bool forward) const {
    int lines = getLineCount();
    auto [startLine, startCol] = documentCursor;

    if (forward) {
        for (int line = startLine; line < lines; ++line) {
            const std::string& lineOfText = buffer.at(line);
            if (lineOfText.empty()) continue;
            int searchStartCol = (line == startLine) ? startCol + 1 : 0;

            size_t foundPos = lineOfText.find(pattern, searchStartCol);
            if (foundPos != std::string::npos) {
                return Position{line, static_cast<int>(foundPos)};
            }
        }
    } else {
        for (int line = startLine; line >= 0; --line) {
            const std::string& lineOfText = buffer.at(line);
            if (lineOfText.empty()) continue;
            int searchEndCol = (line == startLine) ? startCol - 1 : lineOfText.size() - 1;
            if (searchEndCol < 0) continue;

            size_t foundPos = lineOfText.rfind(pattern, searchEndCol);
            if (foundPos != std::string::npos) {
                return Position{line, static_cast<int>(foundPos)};
            }
        }
    }
    return std::nullopt;
}

Position DocumentBuffer::startOfLine(int lineNum) const {
    int lines = getLineCount();
    return Position{std::max(0, std::min(lineNum, lines - 1)), 0};
}

/* --- cursor modifiers relative to current cursor position --- */

void DocumentBuffer::moveCursorLeft(int multiplier) { documentCursor = left(multiplier); }
void DocumentBuffer::moveCursorRight(int multiplier) { documentCursor = right(multiplier); }
void DocumentBuffer::moveCursorUp(int multiplier) { documentCursor = up(multiplier); }
void DocumentBuffer::moveCursorDown(int multiplier) { documentCursor = down(multiplier); }

void DocumentBuffer::moveCursorToStartOfNextWord(int multiplier) { documentCursor = startOfNextWord(multiplier); }
void DocumentBuffer::moveCursorToStartOfPrevWord(int multiplier) { documentCursor = startOfPrevWord(multiplier); }

void DocumentBuffer::moveCursorToLineFirstNonBlank() { documentCursor = lineFirstNonBlank(); }
void DocumentBuffer::moveCursorToLineStart() { documentCursor = lineStart(); }
void DocumentBuffer::moveCursorToLineEnd() { documentCursor = lineEnd(); }
void DocumentBuffer::moveCursorToMatchingParen() { documentCursor = matchingParen(); }
void DocumentBuffer::moveCursorToFirstLineStart() { documentCursor = firstLineStart(); }
void DocumentBuffer::moveCursorToLastLineStart() { documentCursor = lastLineStart(); }

bool DocumentBuffer::moveCursorToNextCharOnLine(char c, int multiplier) {
    std::optional<Position> pos = charOnLine(c, true, multiplier);
    if (!pos.has_value()) return false;
    documentCursor = pos.value();
    lastCharSearch = c;
    wasLastCharSearchForward = true;
    return true;
}

bool DocumentBuffer::moveCursorToPrevCharOnLine(char c, int multiplier) {
    std::optional<Position> pos = charOnLine(c, false, multiplier);
    if (!pos.has_value()) return false;
    documentCursor = pos.value();
    lastCharSearch = c;
    wasLastCharSearchForward = false;
    return true;
}

bool DocumentBuffer::repeatLastCharSearchMovement(int multiplier) {
    std::optional<Position> pos = lastCharSearchMovement(multiplier);
    if (!pos.has_value()) return false;
    documentCursor = pos.value();
    return true;
}

SearchResult DocumentBuffer::moveCursorToNextPattern(const std::string& pattern, int multiplier) {
    Position originalCursor = documentCursor;
    bool wrapped = false;
    
    for (int i = 0; i < multiplier; ++i) {
        std::optional<Position> pos = nextPattern(pattern, true);
        if (!pos.has_value()) {
            // Try wrapping to the beginning
            documentCursor = Position{0, -1}; // Start before position 0 so find includes col 0
            pos = nextPattern(pattern, true);
            
            if (!pos.has_value()) {
                // Not found even after wrapping - pattern doesn't exist in document
                documentCursor = originalCursor;
                return SearchResult::NOT_FOUND;
            }
            wrapped = true;
        }
        documentCursor = pos.value();
    }
    lastPatternSearch = pattern;
    wasLastPatternSearchForward = true;
    return wrapped ? SearchResult::FOUND_WRAPPED : SearchResult::FOUND;
}

SearchResult DocumentBuffer::moveCursorToPrevPattern(const std::string& pattern, int multiplier) {
    Position originalCursor = documentCursor;
    bool wrapped = false;
    
    for (int i = 0; i < multiplier; ++i) {
        std::optional<Position> pos = nextPattern(pattern, false);
        if (!pos.has_value()) {
            // Try wrapping to the end
            int lastLine = getLineCount() - 1;
            int lastLineLen = getLineLength(lastLine);
            documentCursor = Position{lastLine, lastLineLen}; // Start after last char
            pos = nextPattern(pattern, false);
            
            if (!pos.has_value()) {
                // Not found even after wrapping - pattern doesn't exist in document
                documentCursor = originalCursor;
                return SearchResult::NOT_FOUND;
            }
            wrapped = true;
        }
        documentCursor = pos.value();
    }
    lastPatternSearch = pattern;
    wasLastPatternSearchForward = false;
    return wrapped ? SearchResult::FOUND_WRAPPED : SearchResult::FOUND;
}

SearchResult DocumentBuffer::lastPatternSearchMovement() {
    if (!lastPatternSearch.has_value()) return SearchResult::NOT_FOUND;
    
    bool savedDirection = wasLastPatternSearchForward;
    SearchResult result;
    if (wasLastPatternSearchForward) result = moveCursorToNextPattern(lastPatternSearch.value());
    else result = moveCursorToPrevPattern(lastPatternSearch.value());
    wasLastPatternSearchForward = savedDirection;
    return result;
}

SearchResult DocumentBuffer::reverseLastPatternSearchMovement() {
    if (!lastPatternSearch.has_value()) return SearchResult::NOT_FOUND;
    
    bool savedDirection = wasLastPatternSearchForward;
    SearchResult result;
    if (wasLastPatternSearchForward) result = moveCursorToPrevPattern(lastPatternSearch.value());
    else result = moveCursorToNextPattern(lastPatternSearch.value());
    wasLastPatternSearchForward = savedDirection;
    return result;
}

void DocumentBuffer::moveCursorToStartOfLine(int lineNum) { documentCursor = startOfLine(lineNum); }

/* --- undo functionality --- */

DocumentSnapshot DocumentBuffer::createSnapshot() const {
    return DocumentSnapshot{buffer, documentCursor};
}

void DocumentBuffer::restoreFromSnapshot(const DocumentSnapshot& snapshot) {
    buffer = snapshot.buffer;
    documentCursor = snapshot.cursor;
    // Clamp cursor position to ensure it's valid for current mode
    clampCursorOnEditModeExit();
    // Note: hasUnsavedEdits is intentionally NOT restored
    // After undo, the document still has unsaved changes relative to the actual file
}

/* --- text buffer modification --- */

void DocumentBuffer::insertTextAtCursor(std::string_view text) {
    if (text.empty()) return;
    
    size_t start = 0;
    size_t pos;
    
    // Insert line by line
    while ((pos = text.find('\n', start)) != std::string_view::npos) {
        std::string beforeNewline{text.substr(start, pos - start)};
        
        // Get current line reference
        std::string& line = buffer.at(documentCursor.line);
        std::string afterCursor = line.substr(documentCursor.col);
        
        // Insert text before newline into current line
        line = line.substr(0, documentCursor.col) + beforeNewline;
        
        // Insert new line with content after cursor
        buffer.insert(buffer.begin() + documentCursor.line + 1, std::move(afterCursor));
        
        // Move cursor to start of new line
        documentCursor.line++;
        documentCursor.col = 0;
        start = pos + 1;
    }
    
    // Insert remaining text (no newline)
    if (start < text.size()) {
        std::string remaining{text.substr(start)};
        std::string& line = buffer.at(documentCursor.line);
        line.insert(documentCursor.col, remaining);
        // Cursor should be one after last inserted character
        documentCursor.col += remaining.size();
    }
    
    hasUnsavedEdits = true;
}

bool DocumentBuffer::replaceTextStartingAtCursor(std::string_view text) {
    /** TODO: implement replace mode */
    return false;
}

void DocumentBuffer::joinCursorLineWithNextLine() {
    int line = documentCursor.line;
    if (line >= static_cast<int>(buffer.size()) - 1) return;
    
    buffer.at(line) += buffer.at(line + 1);
    buffer.erase(buffer.begin() + line + 1);
    hasUnsavedEdits = true;
}

void DocumentBuffer::joinCursorLineWithPreviousLine() {
    int line = documentCursor.line;
    if (line == 0) return;
    
    int prevLineLen = getLineLength(line - 1);
    buffer.at(line - 1) += buffer.at(line);
    buffer.erase(buffer.begin() + line);
    
    documentCursor = Position{line - 1, prevLineLen};
    hasUnsavedEdits = true;
}


void DocumentBuffer::joinLinesWithSpaceNormalization(int count) {
    // We interpret `count` as the number of lines to join starting at the current line.
    // So count == 2 means "current line + next line", etc.
    if (count <= 1) return;

    int totalLines = getLineCount();
    auto [startLine, startCol] = documentCursor;
    if (startLine < 0 || startLine >= totalLines) return;

    // Clamp to available lines
    int linesToJoin = std::min(count, totalLines - startLine);
    if (linesToJoin <= 1) return;

    std::string result = buffer.at(startLine);

    for (int offset = 1; offset < linesToJoin; ++offset) {
        std::string nextLine = buffer.at(startLine + offset);
        int lineLen = static_cast<int>(nextLine.size());

        // Strip leading whitespace from the next line
        int firstNonSpace = 0;
        while (firstNonSpace < lineLen && 
            std::isspace(static_cast<unsigned char>(nextLine.at(firstNonSpace)))) {
            ++firstNonSpace;
        }
        nextLine = nextLine.substr(firstNonSpace);

        // Only add whitespace if the current result doesn't already end with space
        bool trailingSpace = 
            !result.empty() && std::isspace(static_cast<unsigned char>(result.back()));

        if (!trailingSpace && !result.empty() && !nextLine.empty()) result.push_back(' ');
        result += nextLine;
    }

    // Erase old lines
    int endLine = startLine + linesToJoin - 1;

    eraseRange(Range{Position{startLine, 0}, Position{endLine, getLineLength(endLine)}});

    // put text at cursor
    insertTextAtCursor(result);

    // cursor should be put at the last space of the joined text
    auto pos = result.rfind(' ');
    int targetCol = (pos == std::string::npos) ? 0 : static_cast<int>(pos);

    documentCursor = Position{startLine, targetCol};
}


std::string DocumentBuffer::eraseRange(Range r) {
    std::string erased;

    if (r.start.line == r.end.line) {
        // Single line deletion
        std::string& line = buffer.at(r.start.line);
        erased = line.substr(r.start.col, r.end.col - r.start.col);
        line.erase(r.start.col, r.end.col - r.start.col);
    } else {
        // Multi-line deletion
        std::string& startLine = buffer.at(r.start.line);
        std::string& endLine = buffer.at(r.end.line);
        
        erased = startLine.substr(r.start.col);
        for (int i = r.start.line + 1; i < r.end.line; ++i) erased += "\n" + buffer.at(i);
        erased += "\n" + endLine.substr(0, r.end.col);
        
        // Combine start and end lines
        startLine = startLine.substr(0, r.start.col) + endLine.substr(r.end.col);
        
        // Remove intermediate lines
        buffer.erase(buffer.begin() + r.start.line + 1, buffer.begin() + r.end.line + 1);
    }
    
    // buffer cannot be empty
    if (buffer.empty()) buffer.push_back("");
    
    // Position cursor one before the start of the erased range
    if (r.start.col > 0) {
        // Move to the character before the deletion on the same line
        documentCursor = Position{r.start.line, r.start.col - 1};
    } else if (r.start.line > 0) {
        // At column 0, move to end of previous line
        int prevLine = r.start.line - 1;
        if (prevLine < static_cast<int>(buffer.size())) {
            int prevLineLen = getLineLength(prevLine);
            documentCursor = Position{prevLine, std::max(0, prevLineLen - 1)};
        } else {
            documentCursor = Position{0, 0};
        }
    } else {
        documentCursor = Position{0, 0};
    }
    
    hasUnsavedEdits = true;
    return erased;
}

std::string DocumentBuffer::yankRange(Range r) {
    std::string yanked;
    
    if (r.start.line == r.end.line) {
        yanked = buffer.at(r.start.line).substr(r.start.col, r.end.col - r.start.col);
    } else {
        yanked = buffer.at(r.start.line).substr(r.start.col);
        for (int i = r.start.line + 1; i < r.end.line; ++i) yanked += "\n" + buffer.at(i);
        yanked += "\n" + buffer.at(r.end.line).substr(0, r.end.col);
    }
    
    return yanked;
}
