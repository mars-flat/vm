module file_io;

#ifdef __INTELLISENSE__
#include "file_io.cc"

#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <stdexcept>

#include "../models/document_buffer.cc"
#else
import <string>;
import <vector>;
import <sstream>;
import <fstream>;
import <stdexcept>;

import document_buffer;
#endif

const std::string& FileIO::getFilename() const { return fileName; }
bool FileIO::isReadOnly() const { return readOnly; }
bool FileIO::isNewFile() const { return newFile; }

std::string FileIO::getFileInfoString(const std::string& printFileName) const {
    const std::vector<std::string>& lines = documentBuffer.getBuffer();

    std::ostringstream oss;
    oss << "\"" << printFileName << "\" ";

    if (readOnly) oss << "[readonly] ";
    else if (newFile) oss << "[new] ";

    if (lines.size() == 1 && lines.at(0).empty()) oss << "0";
    else oss << std::to_string(lines.size());
    oss << "L, ";
    oss << documentBuffer.toString().size() << "B";
    
    return oss.str();
}

std::string FileIO::getFileInfoString() const {
    return getFileInfoString(fileName);
}

FileIO::FileIO(DocumentBuffer& documentBuffer, std::string fileName):
    documentBuffer{documentBuffer},
    fileName{std::move(fileName)}
{
    if (static_cast<bool>(std::ifstream{this->fileName})) { // checks if file exists
        newFile = false;
        // creates a temporary ofstream to check if file is writable
        readOnly = !static_cast<bool>(std::ofstream{this->fileName, std::ios::app});
    } else { // new file. Create one ourselves, should be writeable
        newFile = true;
        readOnly = false;
    }
}

FileWriteResult FileIO::saveAs(std::string outputFileName) {
    std::ofstream out{outputFileName};
    if (!out) {
        return FileWriteResult{
            false,
            "Could not open file for writing: " + outputFileName
        };
    }

    const std::vector<std::string>& lines = documentBuffer.getBuffer();
    
    for (size_t i = 0; i < lines.size(); ++i) {
        out << lines.at(i);
        if (i < lines.size() - 1) out << '\n';
    }

    if (!out) {
        return FileWriteResult{
            false,
            "Error while writing to file: " + outputFileName
        };
    }

    // set newFile to false
    newFile = false;

    return FileWriteResult{
        true,
        getFileInfoString(outputFileName) + " written"
    };
}

FileWriteResult FileIO::save() {
    if (fileName.empty()) {
        return FileWriteResult{
            false,
            "No filename specified for saving."
        };
    }
    if (readOnly) {
        return FileWriteResult{
            false,
            "File is read-only: " + fileName
        };
    }
    return saveAs(fileName);
}

FileReadResult FileIO::load(std::string inputFileName) {
    std::ifstream in{inputFileName};
    if (!in) {
        return FileReadResult{
            false,
            "Could not open file for reading: " + inputFileName,
            ""
        };
    }

    std::ostringstream oss;
    oss << in.rdbuf();

    if (!in.eof() && in.fail()) {
        return FileReadResult{
            false,
            "Error while reading file: " + inputFileName,
            ""
        };
    }

    return FileReadResult{
        true,
        "",
        oss.str()
    };
}
