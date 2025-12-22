module file_info_command;

#ifdef __INTELLISENSE__
#include "file_info_command.cc"

#include <memory>

#include "../command.cc"
#include "../../models/model.cc"
#include "../../models/file_io.cc"
#else
import <memory>;

import command;
import model;
import file_io;
#endif

FileInfoCommand::FileInfoCommand(Model& model):
    Command{model, 1} {}

void FileInfoCommand::execute() {
    std::string info = model.getFileIO().getFileInfoString();
    model.getBottomBar().setStatusMessage(info, false);
}

std::unique_ptr<Command> FileInfoCommand::createRepeatable(int) {
    return nullptr;
}
