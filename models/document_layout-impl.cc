module document_layout;

#ifdef __INTELLISENSE__
#include "document_layout.cc"

#include <algorithm>
#include <vector>
#include <utility>
#include <stdexcept>

#include "../models/document_buffer.cc"
#include "../core/position.cc"
#else
import <algorithm>;
import <vector>;
import <utility>;
import <stdexcept>;

import document_buffer;
import position;
#endif

// Track layout state for a document within a fixed viewport.
DocumentLayout::DocumentLayout(DocumentBuffer& buffer, int viewportLines, int viewportCols) :
    buffer{buffer},
    viewportLines{viewportLines},
    viewportCols{viewportCols},
    topDocumentLine{0} {
    if (viewportLines <= 0 || viewportCols <= 0) {
        throw std::invalid_argument("viewportLines and viewportCols must be positive");
    }
}

int DocumentLayout::getTopDocumentLine() const { return topDocumentLine; }
int DocumentLayout::getViewportLines() const { return viewportLines; }

/**
 * Calculate how many visual rows a line of given length takes after wrapping.
 * The minimum value returned is 1, even for empty lines.
 */
int DocumentLayout::wrapCount(int lineLen) const {
    // empty lines still count as one visual line
    return (std::max(1, lineLen) + viewportCols - 1) / viewportCols;
}


/**
 * Calculate the total number of visual rows in the document after wrapping.
 */
int DocumentLayout::totalVisualLines() const {
    int lines = buffer.getLineCount();
    int total = 0;
    for (int i = 0; i < lines; ++i) total += wrapCount(buffer.getLineLength(i));
    return total;
}


/**
 * Resize viewport
 */
void DocumentLayout::setViewportSize(int newViewportLines, int newViewportCols) {
    if (newViewportLines <= 0 || newViewportCols <= 0) {
        throw std::invalid_argument("viewportLines and viewportCols must be positive");
    }

    viewportLines = newViewportLines;
    viewportCols = newViewportCols;

    // Re-evaluate the top to ensure it still starts at a valid line for the new size.
    int currentTopVisual = getVisualLineNumber(topDocumentLine);
    topDocumentLine = findVisibilityEnsuringDocumentLine(currentTopVisual);
}


/**
 * Calculates if the length of the line will take up more 
 * space than total viewport area
 */
bool DocumentLayout::coversViewport(int lineLen) const {
    return lineLen > viewportCols * viewportLines;
}

/**
 * Returns the visual line number where the given document line starts.
 */
int DocumentLayout::getVisualLineNumber(int documentLine) const {
    int visualLine = 0;
    for (int i = 0; i < documentLine; ++i) visualLine += wrapCount(buffer.getLineLength(i));
    return visualLine;
}

/**
 * Given a visual line number, returns the corresponding document line number.
 */
int DocumentLayout::getDocumentLineNumber(int visualLine) const {
    int lineCount = buffer.getLineCount();
    int visualLinesCnt = 0;
    for (int line = 0; line < lineCount; ++line) {
        int next = visualLinesCnt + wrapCount(buffer.getLineLength(line));
        if (visualLine < next) return line;
        visualLinesCnt = next;
    }
    // in the worst case, we return the end of the document
    return lineCount - 1;
}


int DocumentLayout::findVisibilityEnsuringDocumentLine(int visualLineToEnsure) const {
    // 1. Find the target document line (the one containing visualLineToEnsure).
    int targetLine = getDocumentLineNumber(visualLineToEnsure);

    int chosenLine = targetLine;
    int targetWraps = wrapCount(buffer.getLineLength(targetLine));

    int linesLeft = viewportLines - targetWraps;
    while (linesLeft > 0 && chosenLine > 0) {
        int prevLine = chosenLine - 1;
        int prevWraps = wrapCount(buffer.getLineLength(prevLine));
        if (prevWraps <= linesLeft) {
            chosenLine = prevLine;
            linesLeft -= prevWraps;
        } else break;
    }
    return chosenLine;
}


/**
 * Ensures the cursor is visible within the viewport, may mutate topLine (doc line aligned).
 * @returns The visual Position of the cursor within the viewport.
 */
Position DocumentLayout::ensureCursorVisible() {
    int lineCount = buffer.getLineCount();

    // clamp topDocumentLine to valid range
    if (topDocumentLine >= lineCount) topDocumentLine = std::max(0, lineCount - 1);

    auto [cursorLine, cursorCol] = buffer.getCursor();

    /* Calculate the visual position of the cursor */

    /**
     * Definition of segments:
     * A segment is a portion of a line that fits within the viewport columns.
     * 
     * Ex: if viewportCols is 6, and the line is the English alphabet
     * (26 characters long):
     * 
     * abcdef -> segment 0
     * ghijkl -> segment 1
     * mnopqr -> segment 2
     * stuvwx -> segment 3
     * yz     -> segment 4
     */
    
    int cursorVisualLine = 0;
    for (int line = 0; line < cursorLine; ++line) {
        cursorVisualLine += wrapCount(buffer.getLineLength(line));
    }

    int lineWraps = wrapCount(buffer.getLineLength(cursorLine));
    int cursorSegment = std::min(lineWraps - 1, cursorCol / viewportCols);
    cursorVisualLine += cursorSegment;

    int cursorVisualCol = cursorCol - cursorSegment * viewportCols;

    /* Update topDocumentLine so the cursor visual row is within the viewport. */

    if (cursorVisualLine < getVisualLineNumber(topDocumentLine)) {
        // case 1: cursor is above the viewport
        topDocumentLine = getDocumentLineNumber(cursorVisualLine);
    } else if (cursorVisualLine >= getVisualLineNumber(topDocumentLine) + viewportLines) {
        // case 2: cursor is below the viewport
        topDocumentLine = findVisibilityEnsuringDocumentLine(cursorVisualLine);
    }

    // check if cursor is on a line that is too long to fit in the viewport
    // it would have displayed '@' in this case
    // if the cursor gets on this line, scroll to make it visible
    int visualLinesUsedAboveCursor = 0;
    for (int line = topDocumentLine; line < cursorLine; ++line) {
        visualLinesUsedAboveCursor += wrapCount(buffer.getLineLength(line));
    }
    int cursorLineWraps = wrapCount(buffer.getLineLength(cursorLine));
    if (visualLinesUsedAboveCursor + cursorLineWraps > viewportLines) {
        topDocumentLine = cursorLine;
    }

    int lineOffsetFromTop = cursorVisualLine - getVisualLineNumber(topDocumentLine);

    return Position{lineOffsetFromTop, cursorVisualCol};
}

// Scroll by a number of visual rows; bounds enforcement is handled by callers.
void DocumentLayout::scrollByVisualLines(int delta) {
    int currentTopVisual = getVisualLineNumber(topDocumentLine);
    int targetTopVisual = currentTopVisual + delta;
    topDocumentLine = getDocumentLineNumber(targetTopVisual);
}

// Page and half-page scrolling helpers built on visual rows.
void DocumentLayout::scrollPageDown() {
    scrollByVisualLines(viewportLines+1);
}

void DocumentLayout::scrollPageUp() {
    scrollByVisualLines(-(viewportLines+1));
}

void DocumentLayout::scrollHalfPageDown() {
    scrollByVisualLines(viewportLines / 2);
}

void DocumentLayout::scrollHalfPageUp() {
    scrollByVisualLines(-(viewportLines / 2));
}
