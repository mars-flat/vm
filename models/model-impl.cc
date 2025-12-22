module model;

#ifdef __INTELLISENSE__
#include "model.cc"

#include <memory>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>

#include "../core/mode.cc"
#include "../core/observer.cc"
#include "../core/subject.cc"
#include "document_history.cc"
#include "document_buffer.cc"
#include "file_io.cc"
#include "document_layout.cc"
#else
import <memory>;
import <string>;
import <vector>;
import <algorithm>;
import <stdexcept>;

import mode;
import observer;
import subject;
import document_history;
import document_buffer;
import file_io;
import document_layout;
#endif

Model::Model(std::string filename): 
    documentBuffer{},
    documentHistory{documentBuffer},
    fileIO{documentBuffer, std::move(filename)},
    bottomBar{},
    documentLayout{documentBuffer, 1, 1}, // needs to be set later
    shouldQuit{false},
    isCppFile{false}
{
    // initialize the file using fileIO
    if (!fileIO.isNewFile()) {
        FileReadResult result = fileIO.load(fileIO.getFilename());
        if (result.success) {
            documentBuffer.insertTextAtCursor(result.contents);
            documentBuffer.moveCursorToFirstLineStart();
            bottomBar.setText(fileIO.getFileInfoString());
        } else {
            // could not load file
            throw std::runtime_error("Error loading file: " + result.message);
        }
    } else {
        bottomBar.setText(fileIO.getFileInfoString());
    }

    // determine if the file is a C++ file
    const std::string& fname = fileIO.getFilename();
    for (std::string ext : {".cpp", ".cc", ".h"}) {
        if (fname.size() >= ext.size() &&
            fname.compare(fname.size() - ext.size(), ext.size(), ext) == 0) {
            isCppFile = true;
            break;
        }

    }
}


DocumentBuffer& Model::getDocumentBuffer() { return documentBuffer; }

DocumentHistory& Model::getDocumentHistory() { return documentHistory; }

FileIO& Model::getFileIO() { return fileIO; }

BottomBar& Model::getBottomBar() { return bottomBar; }

DocumentLayout& Model::getDocumentLayout() { return documentLayout; }

Mode Model::getMode() const noexcept { return documentBuffer.getMode(); }

void Model::setMode(Mode mode_enum) { documentBuffer.setMode(mode_enum); }

void Model::notifyObserversTemp() {
    notifyObservers();
}

void Model::notifyResize(int lines, int cols) {
    Subject::notifyResize(lines, cols);
}

void Model::requestQuit() {
    shouldQuit = true;
}

bool Model::getShouldQuit() const {
    return shouldQuit;
}

bool Model::getIsCppFile() const {
    return isCppFile;
}
