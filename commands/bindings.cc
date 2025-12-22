module;
#include <ncurses.h>
export module bindings;

#ifdef __INTELLISENSE__

#include <memory>
#include <variant>

#include "command.cc"
#include "../core/mode.cc"
#include "command_factory.cc"
#include "motion/simple_motion_command.cc"
#include "mode/mode_change_command.cc"
#include "editing/operator_command.cc"
#include "editing/open_line_command.cc"
#include "factories/operator_command_factory.cc"
#include "factories/find_char_command_factory.cc"
#include "motion/repeat_find_char_command.cc"
#include "factories/search_mode_factory.cc"
#include "motion/search_command.cc"
#include "misc/undo_command.cc"
#include "misc/file_info_command.cc"
#include "editing/join_lines_command.cc"
#include "editing/paste_command.cc"
#include "editing/erase_char_command.cc"
#include "editing/substitute_command.cc"
#include "motion/scroll_command.cc"
#include "../models/model.cc"
#else
import <memory>;
import <variant>;

import command;
import mode;
import command_factory;
import simple_motion_command;
import mode_change_command;
import operator_command;
import open_line_command;
import paste_command;
import erase_char_command;
import substitute_command;
import scroll_command;
import operator_command_factory;
import find_char_command_factory;
import repeat_find_char_command;
import search_mode_factory;
import search_command;
import undo_command;
import file_info_command;
import join_lines_command;
import model;
#endif

#include <ncurses.h>

export using BindingResult = std::variant<std::unique_ptr<Command>, std::unique_ptr<CommandFactory>>;

export namespace Bindings {
    
    BindingResult getNormalBinding(Model& model, int multiplier, int key) {
        switch (key) {
            // Mode changes
            case 'i':
                return std::make_unique<ModeChangeCommand>(model, ModeKind::INSERT_CHAR_BEFORE);
            case 'a':
                return std::make_unique<ModeChangeCommand>(model, ModeKind::INSERT_CHAR_AFTER);
            case 'I':
                return std::make_unique<ModeChangeCommand>(model, ModeKind::INSERT_START_OF_LINE);
            case 'A':
                return std::make_unique<ModeChangeCommand>(model, ModeKind::INSERT_END_OF_LINE);
            case 'R':
                return std::make_unique<ModeChangeCommand>(model, ModeKind::REPLACE_MODE);
            case ':':
                return std::make_unique<ModeChangeCommand>(model, ModeKind::COMMAND_MODE);

            // Search
            case '/':
                return std::make_unique<ModeChangeCommand>(model, ModeKind::SEARCH_FORWARD);  // forward search
            case '?':
                return std::make_unique<ModeChangeCommand>(model, ModeKind::SEARCH_BACKWARD); // backward search
            case 'n':
                return std::make_unique<SearchCommand>(model, multiplier, false); // repeat search same direction
            case 'N':
                return std::make_unique<SearchCommand>(model, multiplier, true);  // repeat search opposite direction

            // open line
            case 'o':
                return std::make_unique<OpenLineCommand>(model, multiplier, false);
            case 'O':
                return std::make_unique<OpenLineCommand>(model, multiplier, true);

            // Simple motions
            case 'h':
            case KEY_LEFT:
                return std::make_unique<SimpleMotionCommand>(model, multiplier, SimpleMotionKind::LEFT);
            case 'j':
            case KEY_DOWN:
                return std::make_unique<SimpleMotionCommand>(model, multiplier, SimpleMotionKind::DOWN);
            case 'k':
            case KEY_UP:
                return std::make_unique<SimpleMotionCommand>(model, multiplier, SimpleMotionKind::UP);
            case 'l':
            case KEY_RIGHT:
                return std::make_unique<SimpleMotionCommand>(model, multiplier, SimpleMotionKind::RIGHT);
            
            // Word motions
            case 'w': return std::make_unique<SimpleMotionCommand>(model, multiplier, SimpleMotionKind::WORD_NEXT);
            case 'b': return std::make_unique<SimpleMotionCommand>(model, multiplier, SimpleMotionKind::WORD_START_BEFORE_CURSOR);
            
            // Line motions
            case '^': return std::make_unique<SimpleMotionCommand>(model, multiplier, SimpleMotionKind::LINE_FIRST_NON_BLANK);
            case '0': return std::make_unique<SimpleMotionCommand>(model, multiplier, SimpleMotionKind::LINE_START);
            case '$': return std::make_unique<SimpleMotionCommand>(model, multiplier, SimpleMotionKind::LINE_END);
            case '%': return std::make_unique<SimpleMotionCommand>(model, multiplier, SimpleMotionKind::MATCHING_PAREN);
            
            // Find char on line
            case 'f':
                return std::make_unique<FindCharCommandFactory>(true, multiplier);
            case 'F':
                return std::make_unique<FindCharCommandFactory>(false, multiplier);
            case ';':
                return std::make_unique<RepeatFindCharCommand>(model, multiplier);
            
            // Operators - return factory that parses motion
            case 'd': 
                return std::make_unique<OperatorCommandFactory>(OperatorKind::ERASE, key, multiplier);
            case 'c':
                return std::make_unique<OperatorCommandFactory>(OperatorKind::CHANGE, key, multiplier);
            case 'y': 
                return std::make_unique<OperatorCommandFactory>(OperatorKind::YANK, key, multiplier);
            
            // Undo
            case 'u':
                return std::make_unique<UndoCommand>(model, multiplier);
            
            // Join lines
            case 'J':
                return std::make_unique<JoinLinesCommand>(model, multiplier);
            
            // Paste
            case 'p':
                return std::make_unique<PasteCommand>(model, multiplier, true);   // after
            case 'P':
                return std::make_unique<PasteCommand>(model, multiplier, false);  // before
            
            // Erase char (x/X)
            case 'x':
                return std::make_unique<EraseCharCommand>(model, multiplier, true);   // at cursor
            case 'X':
                return std::make_unique<EraseCharCommand>(model, multiplier, false);  // before cursor
            
            // Substitute (s/S)
            case 's':
                return std::make_unique<SubstituteCommand>(model, multiplier, false);  // char
            case 'S':
                return std::make_unique<SubstituteCommand>(model, multiplier, true);   // line
            
            // Scroll commands (Ctrl+B/D/F/U)
            case 2:   // Ctrl+B - page up
                return std::make_unique<ScrollCommand>(model, multiplier, ScrollKind::PAGE_UP);
            case 6:   // Ctrl+F - page down
                return std::make_unique<ScrollCommand>(model, multiplier, ScrollKind::PAGE_DOWN);
            case 21:  // Ctrl+U - half page up
                return std::make_unique<ScrollCommand>(model, multiplier, ScrollKind::HALF_UP);
            case 4:   // Ctrl+D - half page down
                return std::make_unique<ScrollCommand>(model, multiplier, ScrollKind::HALF_DOWN);
            case 7:   // Ctrl+G - file info
                return std::make_unique<FileInfoCommand>(model);
            
            default: return std::unique_ptr<Command>{nullptr};
        }
    }
}
