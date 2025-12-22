module;
export module model;

#ifdef __INTELLISENSE__
#include <string>
#include <vector>
#include <memory>
#include <algorithm>

#include "../core/mode.cc"
#include "../core/observer.cc"
#include "../core/subject.cc"
#include "file_io.cc"
#include "document_buffer.cc"
#include "document_history.cc"
#include "bottom_bar.cc"
#include "document_layout.cc"
#else
import <string>;
import <vector>;
import <memory>;
import <algorithm>;

import mode;
import observer;
import subject;
import file_io;
import document_buffer;
import document_history;
import bottom_bar;
import document_layout;
#endif

export using Mode = ::Mode;


/**
 * The model encapsulates all core business logic
 * components of the text editor.
 */
export class Model : public Subject {
    DocumentBuffer documentBuffer;
    DocumentHistory documentHistory;
    FileIO fileIO;
    BottomBar bottomBar;
    DocumentLayout documentLayout;
    bool shouldQuit;
    bool isCppFile;
public:
    Model(std::string filename);

    DocumentBuffer& getDocumentBuffer();
    DocumentHistory& getDocumentHistory();
    FileIO& getFileIO();
    BottomBar& getBottomBar();
    DocumentLayout& getDocumentLayout();

    void setMode(Mode mode_enum);
    Mode getMode() const noexcept;

    void notifyObserversTemp();
    void notifyResize(int lines, int cols);
    
    void requestQuit();
    bool getShouldQuit() const;

    bool getIsCppFile() const;
};
