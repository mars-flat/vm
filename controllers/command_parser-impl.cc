module command_parser;

#ifdef __INTELLISENSE__
#include "command_parser.cc"

#include <cctype>
#include <memory>
#include <optional>
#include <variant>

#include "../core/mode.cc"
#include "../models/model.cc"
#include "../commands/command.cc"  
#include "../commands/bindings.cc"
#include "../commands/factories/insert_mode_factory.cc"
#include "../commands/factories/command_mode_factory.cc"
#include "../commands/factories/search_mode_factory-impl.cc"
#include "../commands/misc/repeat_command.cc"
#include "command_invoker.cc"
#else
import <cctype>;
import <memory>;
import <optional>;
import <variant>;

import mode;
import model;
import command;
import bindings;
import insert_mode_factory;
import command_mode_factory;
import search_mode_factory;
import repeat_command;
import command_invoker;
#endif

CommandParser::CommandParser(Model& model, CommandInvoker& invoker):
    model{model}, 
    invoker{invoker},
    multiplierBuffer{std::nullopt},
    currentFactory{nullptr} {}


void CommandParser::resetParserState() {
    multiplierBuffer.reset();
    currentFactory.reset();
}
    
std::unique_ptr<CommandFactory> CommandParser::createModeFactory(Mode mode) {
    switch (mode) {
        case Mode::INSERT:
            return std::make_unique<InsertModeFactory>();
        case Mode::REPLACE:
            // TODO: ReplaceModeFactory
            return nullptr;
        case Mode::COMMAND:
            return std::make_unique<CommandModeFactory>();
        case Mode::SEARCH_FORWARD:
            return std::make_unique<SearchModeFactory>(true);
        case Mode::SEARCH_BACKWARD:
            return std::make_unique<SearchModeFactory>(false);
        default:
            return nullptr;
    }
}

std::unique_ptr<Command> CommandParser::parseNormalModeKey(int key) {
    int multiplier = multiplierBuffer.value_or(1);
    
    // set the multiplier. First digit cannot be 0
    if (!multiplierBuffer.has_value() && key >= '1' && key <= '9') {
        multiplierBuffer = key - '0';
        return nullptr;
    }

    // accumulate multiplier digits
    if (multiplierBuffer.has_value() && key >= '0' && key <= '9') {
        multiplierBuffer = multiplierBuffer.value() * 10 + (key - '0');
        return nullptr;
    }
    
    // Special case: repeat last change
    if (key == '.') {
        multiplierBuffer.reset();
        return std::make_unique<RepeatCommand>(model, multiplier, invoker);
    }

    /**
     * At this point, the key is either unbound or is bound to a command.
     * 
     * getNormalBinding() returns one of:
     * - unique_ptr<Command>: direct command to execute
     * - unique_ptr<CommandFactory>: factory to handle further input
     * - nothing: unbound key
     */
    BindingResult result = Bindings::getNormalBinding(model, multiplier, key);

    // Check for direct command
    if (std::holds_alternative<std::unique_ptr<Command>>(result)) {
        // direct command; return so the parser can run it
        std::unique_ptr<Command> cmd = std::get<std::unique_ptr<Command>>(std::move(result));
        multiplierBuffer.reset();
        return cmd;
    // check for factory
    } else if (std::holds_alternative<std::unique_ptr<CommandFactory>>(result)) {
        // factory; set as current and wait for next key
        // DON'T feed the initial key - it was used to create the factory
        currentFactory = std::get<std::unique_ptr<CommandFactory>>(std::move(result));
        multiplierBuffer.reset();
        return nullptr;  // wait for next key
    // no binding
    } else {
        multiplierBuffer.reset();
        return nullptr;
    }
}

/**
 * Controller calls this method with each key press.
 * 
 * If a factory is active, always feeds the key to it.
 * 
 * Otherwise, if the mode is NORMAL, transfers to parseNormalModeKey().
 * 
 * If the mode is non-NORMAL, creates a factory for that mode and feeds the key to it.
 */
std::unique_ptr<Command> CommandParser::parseCommand(int key) {
    // feed key to current factory if exists
    if (currentFactory) {
        std::unique_ptr<Command> cmd = currentFactory->feed(model, key);
        if (currentFactory->isComplete()) resetParserState();
        return cmd;
    }
    
    // No active factory
    Mode mode = model.getMode();
    
    if (mode == Mode::NORMAL) {
        // remove any status message
        model.getBottomBar().reset();
        // Normal mode has special handling (multipliers, bindings)
        return parseNormalModeKey(key);
    }
    
    // Non-normal modes: create factory for that mode and feed key
    currentFactory = createModeFactory(mode);
    
    std::unique_ptr<Command> cmd = currentFactory->feed(model, key);
    if (currentFactory->isComplete()) resetParserState();
    return cmd;
}
