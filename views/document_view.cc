export module document_view;

#ifdef __INTELLISENSE__
#include "view.cc"
#include "syntax_highlighter.cc"

#include "../models/model.cc"
#else
import view;
import syntax_highlighter;

import model;
#endif

/**
 * The document view is responsible for rendering the document buffer
 * onto the screen, applying syntax highlighting as needed.
 */
export class DocumentView : public View {
    int viewportLines;
    int viewportCols;
    SyntaxHighlighter highlighter;
    
    void drawDocument();
public:
    DocumentView(int windowLines, int windowColumns, int topMostLine, int leftMostCol, Model& m);

    void render() override;
    void resize(int lines, int cols) override;
};