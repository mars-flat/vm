export module file_io;

#ifdef __INTELLISENSE__
#include <string>
#include <vector>
#include <sstream>
#include <fstream>

#include "../models/document_buffer.cc"
#else
import <string>;
import <vector>;
import <sstream>;
import <fstream>;

import document_buffer;
#endif

export struct FileWriteResult {
    bool success;
    std::string message;
};

export struct FileReadResult {
    bool success;
    std::string message;
    std::string contents;
};

/**
 * This class handles file input/output operations.
 */
export class FileIO {
    DocumentBuffer& documentBuffer;
    std::string fileName;
    bool newFile;
    bool readOnly;

public:
    FileIO(DocumentBuffer& documentBuffer, std::string fileName);

    const std::string& getFilename() const;
    bool isReadOnly() const;
    bool isNewFile() const;

    std::string getFileInfoString(const std::string& printFileName) const;
    std::string getFileInfoString() const;

    FileWriteResult saveAs(std::string outputFileName);

    // write to current fileName
    FileWriteResult save();

    FileReadResult load(std::string inputFileName);
};
