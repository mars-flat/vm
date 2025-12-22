module command_mode_factory;

#ifdef __INTELLISENSE__
#include "command_mode_factory.cc"

#include <memory>
#include <string>
#include <cctype>
#include <sstream>

#include "../command.cc"
#include "../command_factory.cc"
#include "../mode/mode_change_command.cc"
#include "../misc/write_command.cc"
#include "../misc/quit_command.cc"
#include "../misc/write_quit_command.cc"
#include "../motion/go_to_line_command.cc"
#include "../editing/insert_text_command.cc"
#include "../../models/model.cc"
#include "../../models/file_io.cc"
#include "../../core/mode.cc"
#else
import <memory>;
import <string>;
import <cctype>;
import <sstream>;

import command;
import command_factory;
import mode_change_command;
import write_command;
import quit_command;
import write_quit_command;
import go_to_line_command;
import insert_text_command;
import model;
import file_io;
import mode;
#endif

#include <ncurses.h>

CommandModeFactory::CommandModeFactory():
    buffer{},
    complete{false} {}

std::unique_ptr<Command> CommandModeFactory::feed(Model& model, int key) {
    // ESC - cancel command, return to normal mode
    if (key == 27) {
        model.getBottomBar().reset();
        complete = true;
        return std::make_unique<ModeChangeCommand>(model, ModeKind::NORMAL_MODE);
    }
    
    // Enter - parse command and create appropriate command
    if (key == '\n' || key == KEY_ENTER) {
        model.getBottomBar().reset();
        model.setMode(Mode::NORMAL);
        complete = true;
        
        // Parse and create command
        if (buffer == "w") {
            return std::make_unique<WriteCommand>(model);
        } else if (buffer.size() >= 2 && buffer.at(0) == 'w' && buffer.at(1) == ' ') {
            // :w {filename}
            std::string filename = buffer.substr(2);
            // Trim whitespace
            while (!filename.empty() && std::isspace(filename.front())) filename.erase(0, 1);
            while (!filename.empty() && std::isspace(filename.back())) filename.pop_back();

            if (!filename.empty()) return std::make_unique<WriteCommand>(model, filename);
            return std::make_unique<WriteCommand>(model);
        } else if (buffer == "q") {
            return std::make_unique<QuitCommand>(model, false);
        } else if (buffer == "q!") {
            return std::make_unique<QuitCommand>(model, true);
        } else if (buffer == "wq") {
            return std::make_unique<WriteQuitCommand>(model);
        } else if (buffer.size() >= 2 && buffer.at(0) == 'r' && buffer.at(1) == ' ') {
            // :r {filename}
            std::string filename = buffer.substr(2);
            // Trim whitespace
            while (!filename.empty() && std::isspace(filename.front())) filename.erase(0, 1);
            while (!filename.empty() && std::isspace(filename.back())) filename.pop_back();

            if (!filename.empty()) {
                // Read file and create InsertTextCommand
                FileReadResult result = model.getFileIO().load(filename);
                if (result.success) {
                    // Create InsertTextCommand with file contents
                    // Set mode to normal since InsertTextCommand doesn't handle mode transitions
                    model.setMode(Mode::NORMAL);
                    return std::make_unique<InsertTextCommand>(model, result.contents);
                } else {
                    // Show error message in bottom bar and stay in command mode
                    model.getBottomBar().setPrefix("");
                    model.getBottomBar().setText(result.message);
                    return std::make_unique<ModeChangeCommand>(model, ModeKind::NORMAL_MODE);
                }
            }
        } else if (buffer == "0") {
            // Go to first line (0-based)
            return std::make_unique<GoToLineCommand>(model, 0);
        } else if (buffer == "$") {
            // Go to last line
            int lastLine = model.getDocumentBuffer().getLineCount() - 1;
            return std::make_unique<GoToLineCommand>(model, lastLine);
        } else {
            // Try to parse as line number
            bool isNumeric = true;
            for (char c : buffer) {
                if (!std::isdigit(c)) {
                    isNumeric = false;
                    break;
                }
            }
            if (isNumeric && !buffer.empty()) {
                std::istringstream iss(buffer);
                int lineNum;
                iss >> lineNum;
                if (lineNum > 0) --lineNum; // Convert to 0-indexed

                // Clamp to valid range
                int maxLine = model.getDocumentBuffer().getLineCount() - 1;
                lineNum = std::min(std::max(0, lineNum), maxLine);
                return std::make_unique<GoToLineCommand>(model, lineNum);
            }
        }
        
        // Invalid command - display error and return to normal

        model.getBottomBar().setStatusMessage("Not an editor command: " + buffer, false, true);
        return std::make_unique<ModeChangeCommand>(model, ModeKind::NORMAL_MODE);
    }
    
    // Backspace
    if (key == KEY_BACKSPACE || key == 127) {
        if (buffer.empty()) {
            // go back to normal mode
            model.getBottomBar().reset();
            complete = true;
            return std::make_unique<ModeChangeCommand>(model, ModeKind::NORMAL_MODE);
        } else {
            buffer.pop_back();
            model.getBottomBar().setPrefix(":");
            model.getBottomBar().setText(buffer);
            model.getBottomBar().setCursorPosition(buffer.size());
            return nullptr;
        }
    }
    
    // Printable characters (ASCII 32 to 126)
    if (key >= 32 && key <= 126) {
        buffer += static_cast<char>(key);
        model.getBottomBar().setPrefix(":");
        model.getBottomBar().setText(buffer);
        model.getBottomBar().setCursorPosition(buffer.size());
        return nullptr;
    }
    
    // Unhandled key - ignore
    return nullptr;
}
