export module command_parser;

#ifdef __INTELLISENSE__
#include <memory>
#include <optional>
#include <variant>

#include "../models/model.cc"
#include "../models/document_buffer.cc"
#include "../commands/command.cc"  
#include "../commands/command_factory.cc"
#include "../commands/bindings.cc"
#include "../commands/factories/insert_mode_factory.cc"
#include "../commands/factories/command_mode_factory.cc"
#include "command_invoker.cc"
#else
import <memory>;
import <optional>;
import <variant>;

import model;
import document_buffer;
import command;
import command_factory;
import bindings;
import insert_mode_factory;
import command_mode_factory;
import command_invoker;
#endif

export class CommandParser {
    Model& model;
    CommandInvoker& invoker;
    std::optional<int> multiplierBuffer;
    std::unique_ptr<CommandFactory> currentFactory;

    void resetParserState();
    std::unique_ptr<Command> parseNormalModeKey(int key);

    /**
     * All non-normal modes shall use their own factories.
     */
    std::unique_ptr<CommandFactory> createModeFactory(Mode mode);

public:
    CommandParser(Model& model, CommandInvoker& invoker);

    std::unique_ptr<Command> parseCommand(int key);
};
