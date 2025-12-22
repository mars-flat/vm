module document_view;

#ifdef __INTELLISENSE__
#include "document_view.cc"
#include "syntax_highlighter.cc"

#include <string>
#include <vector>
#include <utility>
#include <algorithm>

#include "../models/model.cc"
#include "../models/document_layout.cc"
#include "../core/position.cc"
#else
import <string>;
import <vector>;
import <utility>;
import <algorithm>;

import model;
import document_layout;
import position;
import syntax_highlighter;
#endif

#include <ncurses.h>

static constexpr int MIN_WIDTH = 3;
static constexpr int LINE_NUMBER_COLOR_PAIR = 3;
static constexpr int PLACEHOLDER_COLOR_PAIR = 4;

// Syntax highlighting color pairs (defined in ncurses_context-impl.cc)
static constexpr int KEYWORD_COLOR = 10;
static constexpr int NUMBER_COLOR = 11;
static constexpr int STRING_COLOR = 12;
static constexpr int IDENTIFIER_COLOR = 13;
static constexpr int COMMENT_COLOR = 14;
static constexpr int PREPROCESSOR_COLOR = 15;
static constexpr int MISMATCHED_BRACKET_COLOR = 16;


int getColorPairForToken(TokenKind kind) {
    switch (kind) {
        case TokenKind::KEYWORD: return KEYWORD_COLOR;
        case TokenKind::NUMBER: return NUMBER_COLOR;
        case TokenKind::STRING: return STRING_COLOR;
        case TokenKind::IDENTIFIER: return IDENTIFIER_COLOR;
        case TokenKind::COMMENT: return COMMENT_COLOR;
        case TokenKind::PREPROCESSOR: return PREPROCESSOR_COLOR;
        case TokenKind::MISMATCHED_BRACKET: return MISMATCHED_BRACKET_COLOR;
        default: return 0; // normal text
    }
}


// for any lines with a line count, this gets the width
int lineCountWidth(int numLines) {
    int maxDigits = 0;
    while (numLines > 0) {
        numLines /= 10;
        ++maxDigits;
    }
    return std::max(MIN_WIDTH, maxDigits) + 1; // padding after number
}


DocumentView::DocumentView(int windowLines, int windowColumns, int topMostLine, int leftMostCol, Model& m) :
    View{windowLines, windowColumns, topMostLine, leftMostCol, m},
    viewportLines{windowLines},
    viewportCols{windowColumns - lineCountWidth(m.getDocumentBuffer().getLineCount())}
{
    m.getDocumentLayout().setViewportSize(viewportLines, viewportCols);
}


void DocumentView::drawDocument() {
    const std::vector<std::string>& text = model.getDocumentBuffer().getBuffer();
    int numLines = static_cast<int>(text.size());

    DocumentLayout& layout = model.getDocumentLayout();
    auto [cursorLine, cursorCol] = layout.ensureCursorVisible();

    int lineNumberWidth = lineCountWidth(numLines);
    int topLine = layout.getTopDocumentLine();
    int currentRow = 0;

    /**
     * Syntax Highlighting for C++
     */
    std::vector<std::vector<Token>> allTokens;
    if (model.getIsCppFile()) allTokens = highlighter.tokenizeDocument(text);

    // render rows until viewport filled
    for (int docLine = topLine; currentRow < viewportLines && docLine < numLines; ++docLine) {
        const std::string& line = text.at(docLine);
        int lineLen = static_cast<int>(line.size());
        int wraps = layout.wrapCount(static_cast<int>(line.size()));

        if (currentRow + wraps > viewportLines) {
            // the line is too long to fit in the viewport with wrapping
            while (currentRow < viewportLines) {
                wattron(win, COLOR_PAIR(PLACEHOLDER_COLOR_PAIR));
                mvwprintw(win, currentRow, lineNumberWidth - 2, "@");
                wattroff(win, COLOR_PAIR(PLACEHOLDER_COLOR_PAIR));
                ++currentRow;
            }
            break;
        }

        int startCol = 0;
        int remaining = static_cast<int>(lineLen);
        for (int segment = 0; segment < wraps && currentRow < viewportLines; ++segment) {
            int length = std::max(0, std::min(viewportCols, remaining));

            // line number on first segment only
            if (segment == 0) {
                wattron(win, COLOR_PAIR(LINE_NUMBER_COLOR_PAIR));
                mvwprintw(win, currentRow, 0, "%*d ", lineNumberWidth-1, docLine + 1);
                wattroff(win, COLOR_PAIR(LINE_NUMBER_COLOR_PAIR));
            } else {
                mvwprintw(win, currentRow, 0, "%*s ", lineNumberWidth-1, "");
            }

            /**
             * Syntax Highlighting for CPP files
             */
            if (model.getIsCppFile()) {
                const std::vector<Token>& tokens = allTokens.at(docLine);
                int col = lineNumberWidth;
                for (const Token& token : tokens) {
                    // Calculate overlap between token and current segment [startCol, startCol + length)
                    int tokenEnd = token.start + token.length;
                    int segmentEnd = startCol + length;
                    
                    // Skip tokens that end before our segment starts
                    if (tokenEnd <= startCol) continue;
                    // Stop if token starts after our segment ends
                    if (token.start >= segmentEnd) break;
                    
                    // Calculate the visible portion of this token in the current segment
                    int visibleStart = std::max(token.start, startCol);
                    int visibleEnd = std::min(tokenEnd, segmentEnd);
                    int visibleLen = visibleEnd - visibleStart;
                    
                    if (visibleLen > 0) {
                        std::string tokenText = line.substr(visibleStart, visibleLen);
                        int colorPair = getColorPairForToken(token.kind);
                        bool bold = (token.kind == TokenKind::KEYWORD);
                    
                        if (bold) wattron(win, A_BOLD);
                        if (colorPair != 0) wattron(win, COLOR_PAIR(colorPair));
                        mvwprintw(win, currentRow, col, "%s", tokenText.c_str());
                        if (colorPair != 0) wattroff(win, COLOR_PAIR(colorPair));
                        if (bold) wattroff(win, A_BOLD);

                        col += visibleLen;
                    }
                }
            } else {
                std::string slice = (startCol < lineLen) ? line.substr(startCol, length) : "";
                mvwprintw(win, currentRow, lineNumberWidth, "%s", slice.c_str());
            }

            startCol += length;
            remaining = std::max(0, lineLen - startCol);
            ++currentRow;
        }
    }

    // fill remaining rows with tildes
    while (currentRow < viewportLines) {
        wattron(win, COLOR_PAIR(PLACEHOLDER_COLOR_PAIR));
        mvwprintw(win, currentRow, 0, "~");
        wattroff(win, COLOR_PAIR(PLACEHOLDER_COLOR_PAIR));
        ++currentRow;
    }

    wmove(win, cursorLine, lineNumberWidth + cursorCol);
}


void DocumentView::render() {
    drawDocument();
}


void DocumentView::resize(int lines, int cols) {
    resizeWindow(lines - 1, cols, 0, 0);

    viewportLines = windowLines;
    viewportCols = windowColumns - lineCountWidth(model.getDocumentBuffer().getLineCount());
    
    DocumentLayout& layout = model.getDocumentLayout();
    layout.setViewportSize(viewportLines, viewportCols);
    layout.ensureCursorVisible();

    update();
}