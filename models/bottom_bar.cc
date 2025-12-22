export module bottom_bar;

#ifdef __INTELLISENSE__
#include <string>
#include <cstddef>
#else
import <string>;
import <cstddef>;
#endif


/**
 * Business logic for the bottom bar of the application.
 * 
 * Exposes methods to set/get the text, prefix, cursor position, and styles.
 */
export class BottomBar {
    std::string prefix;
    std::string text;
    int cursorPosition;
    bool errorText;
    bool boldText;


public:
    BottomBar();

    const std::string& getText() const;
    const std::string& getPrefix() const;
    int getCursorPosition() const;

    bool isBoldText() const;
    bool isErrorText() const;

    void setBoldText(bool bold);
    void setErrorText(bool error);

    void setText(const std::string& newText);
    void setPrefix(const std::string& newPrefix);
    void setCursorPosition(int position);

    void reset();

    void setCommandLine(std::string newPrefix, std::string newText);
    void setStatusMessage(std::string message, bool isBold, bool isError = false);

    bool isEmpty() const;
};
