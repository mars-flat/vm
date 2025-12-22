module bottom_bar;

#ifdef __INTELLISENSE__
#include "bottom_bar.cc"
#include <algorithm>
#else
import <algorithm>;
#endif

BottomBar::BottomBar():
    prefix{},
    text{},
    cursorPosition{0},
    errorText{false},
    boldText{false} {}

const std::string& BottomBar::getText() const { return text; }
const std::string& BottomBar::getPrefix() const { return prefix; }
int BottomBar::getCursorPosition() const { return cursorPosition; }
bool BottomBar::isBoldText() const { return boldText; }
bool BottomBar::isErrorText() const { return errorText; }
void BottomBar::setBoldText(bool bold) { boldText = bold; }
void BottomBar::setErrorText(bool error) { errorText = error; }

void BottomBar::setText(const std::string& newText) {
    text = newText;
    // Keep cursor in range
    if (cursorPosition > static_cast<int>(text.size())) {
        cursorPosition = text.size();
    }
}

void BottomBar::setPrefix(const std::string& newPrefix) { prefix = newPrefix; }

void BottomBar::setCursorPosition(int position) {
    cursorPosition = std::min(position, static_cast<int>(text.size()));
}

void BottomBar::reset() {
    prefix.clear();
    text.clear();
    cursorPosition = 0;
    boldText = false;
    errorText = false;
}

bool BottomBar::isEmpty() const { return prefix.empty() && text.empty(); }

void BottomBar::setCommandLine(std::string newPrefix, std::string newText) {
    prefix = std::move(newPrefix);
    text = std::move(newText);
    cursorPosition = text.size();
    setBoldText(false);
    setErrorText(false);
}

void BottomBar::setStatusMessage(std::string message, bool isBold, bool isError) {
    prefix.clear();
    text = std::move(message);
    cursorPosition = text.size();
    setBoldText(isBold);
    setErrorText(isError);
}
