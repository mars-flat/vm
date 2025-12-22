export module document_layout;

#ifdef __INTELLISENSE__
#include <vector>
#include <utility>
#include <stdexcept>

#include "../models/document_buffer.cc"
#include "../core/position.cc"
#else
import <vector>;
import <utility>;
import <stdexcept>;

import document_buffer;
import position;
#endif


/**
 * This class manages the visual layout of the document
 * and has methods to calculate the visual cursor position
 * and word wrapping based on the current viewport size.
 */
export class DocumentLayout {
    DocumentBuffer& buffer;
    int viewportLines;
    int viewportCols;

    // top document line (must be the start of a document line, not a segment)
    int topDocumentLine;

    int totalVisualLines() const;

    int getVisualLineNumber(int visualLineToEnsure) const;
    int getDocumentLineNumber(int visualLineToEnsure) const;
    int findVisibilityEnsuringDocumentLine(int visualLineToEnsure) const;
public:
    DocumentLayout(DocumentBuffer& buffer, int viewportLines, int viewportCols);

    int getTopDocumentLine() const;
    int getViewportLines() const;

    void setViewportSize(int viewportLines, int viewportCols);

    Position ensureCursorVisible();

    int wrapCount(int lineLen) const;
    bool coversViewport(int lineLen) const;

    void scrollByVisualLines(int delta);
    void scrollPageDown();
    void scrollPageUp();
    void scrollHalfPageDown();
    void scrollHalfPageUp();
};
