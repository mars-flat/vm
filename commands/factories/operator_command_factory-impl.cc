module operator_command_factory;

#ifdef __INTELLISENSE__
#include "operator_command_factory.cc"

#include <memory>
#include <optional>
#include <ncurses.h>

#include "../command.cc"
#include "../command_factory.cc"
#include "../editing/operator_command.cc"
#include "../motion/simple_motion_command.cc"
#include "../../models/model.cc"
#else
import <memory>;
import <optional>;

import command;
import command_factory;
import operator_command;
import simple_motion_command;
import model;
#endif

#include <ncurses.h>

OperatorCommandFactory::OperatorCommandFactory(OperatorKind kind, int opChar, int operatorMultiplier):
    opKind{kind}, 
    opChar{opChar}, 
    operatorMultiplier{operatorMultiplier},
    motionMultiplier{std::nullopt},
    complete{false} {}

SimpleMotionKind keyToMotion(int key) {
    switch (key) {
        case 'h':
        case KEY_LEFT: return SimpleMotionKind::LEFT;
        case 'j':
        case KEY_DOWN: return SimpleMotionKind::DOWN;
        case 'k':
        case KEY_UP: return SimpleMotionKind::UP;
        case 'l':
        case KEY_RIGHT: return SimpleMotionKind::RIGHT;
        case 'w': return SimpleMotionKind::WORD_NEXT;
        case 'b': return SimpleMotionKind::WORD_START_BEFORE_CURSOR;
        case '^': return SimpleMotionKind::LINE_FIRST_NON_BLANK;
        case '0': return SimpleMotionKind::LINE_START;
        case '$': return SimpleMotionKind::LINE_END;
        case '%': return SimpleMotionKind::MATCHING_PAREN;
        default: return SimpleMotionKind::NONE;
    }
}

std::unique_ptr<Command> OperatorCommandFactory::feed(Model& m, int key) {
    // Check for linewise operation (dd, cc, yy)
    if (key == opChar) {
        complete = true;
        return std::make_unique<OperatorCommand>(
            m, operatorMultiplier, opKind, SimpleMotionKind::NONE, true
        );
    }
    
    // Check for digit (motion multiplier)
    if (key >= '1' && key <= '9') {
        int digit = key - '0';
        motionMultiplier = motionMultiplier.value_or(0) * 10 + digit;
        return nullptr;
    }
    if (key >= '0' && key <= '9' && motionMultiplier.has_value()) {
        int digit = key - '0';
        motionMultiplier = motionMultiplier.value() * 10 + digit;
        return nullptr;
    }
    
    // Try to parse as motion
    SimpleMotionKind motion = keyToMotion(key);
    complete = true;
    if (motion == SimpleMotionKind::NONE) {
        return nullptr;
    } else {
        int totalMultiplier = operatorMultiplier * motionMultiplier.value_or(1);
        return std::make_unique<OperatorCommand>(m, totalMultiplier, opKind, motion, false);
    }
}

