module insert_text_command;

#ifdef __INTELLISENSE__
#include "insert_text_command.cc"

#include <memory>
#include <string>

#include "../command.cc"
#include "../../models/model.cc"
#include "../../models/document_buffer.cc"
#else
import <memory>;
import <string>;

import command;
import model;
import document_buffer;
#endif

InsertTextCommand::InsertTextCommand(Model& model, std::string text, int multiplier):
    Command{model, multiplier}, text{std::move(text)} {}

void InsertTextCommand::execute() {
    for (int i = 0; i < multiplier; ++i) {
        model.getDocumentBuffer().insertTextAtCursor(text);
    }
}

std::unique_ptr<Command> InsertTextCommand::createRepeatable(int multiplier) {
    return std::make_unique<InsertTextCommand>(model, text, multiplier);
}

