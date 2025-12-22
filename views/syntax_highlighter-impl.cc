module syntax_highlighter;

#ifdef __INTELLISENSE__
#include "syntax_highlighter.cc"

#include <unordered_set>
#include <string>
#include <vector>
#include <utility>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#else
import <unordered_set>;
import <string>;
import <vector>;
import <utility>;
import <algorithm>;
import <cctype>;
import <stdexcept>;
#endif

SyntaxHighlighter::SyntaxHighlighter():
    keywords{
        "alignas",
        "alignof",
        "and",
        "and_eq",
        "asm",
        "atomic_cancel",
        "atomic_commit",
        "atomic_noexcept",
        "auto",
        "bitand",
        "bitor",
        "bool",
        "break",
        "case",
        "catch",
        "char",
        "char8_t",
        "char16_t",
        "char32_t",
        "class",
        "compl",
        "concept",
        "const",
        "consteval",
        "constexpr",
        "constinit",
        "const_cast",
        "continue",
        "contract_assert",
        "co_await",
        "co_return",
        "co_yield",
        "decltype",
        "default",
        "erase",
        "do",
        "double",
        "dynamic_cast",
        "else",
        "enum",
        "explicit",
        "export",
        "extern",
        "false",
        "float",
        "for",
        "friend",
        "goto",
        "if",
        "inline",
        "int",
        "long",
        "mutable",
        "namespace",
        "new",
        "noexcept",
        "not",
        "not_eq",
        "nullptr",
        "operator",
        "or",
        "or_eq",
        "private",
        "protected",
        "public",
        "reflexpr",
        "register",
        "reinterpret_cast",
        "requires",
        "return",
        "short",
        "signed",
        "sizeof",
        "static",
        "static_assert",
        "static_cast",
        "struct",
        "switch",
        "synchronized",
        "template",
        "this",
        "thread_local",
        "throw",
        "true",
        "try",
        "typedef",
        "typeid",
        "typename",
        "union",
        "unsigned",
        "using",
        "virtual",
        "void",
        "volatile",
        "wchar_t",
        "while",
        "xor",
        "xor_eq",
        // identifiers with special meaning. Treat as keywords.
        "final",
        "override",
        "import",
        "module",
    },
    preprocessor_directives{
        "if",
        "elif",
        "else",
        "endif",
        "ifdef",
        "ifndef",
        "elifdef",
        "elifndef",
        "define",
        "undef",
        "include",
        "embed",
        "line",
        "error",
        "warning",
        "pragma",
    }
{}

bool isSpace(char c) {
    return std::isspace(static_cast<unsigned char>(c));
}

bool isIdentifierStart(char c) {
    return std::isalpha(static_cast<unsigned char>(c)) || c == '_';
}

bool isIdentifierChar(char c) {
    return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
}

/**
 * Supports syntax highlighting for digits up to base 16.
 */
bool isUpToHexDigit(char c) {
    char lower = std::tolower(static_cast<unsigned char>(c));
    return std::isdigit(static_cast<unsigned char>(c)) || (lower >= 'a' && lower <= 'f');
}

bool isBracket(char c) {
    return c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}';
}

bool hasMatchingParen(const std::vector<std::string>& buffer, int startLine, int startCol) {
    int lines = static_cast<int>(buffer.size());
    if (buffer.at(startLine).empty()) return false;
    char currentChar = buffer.at(startLine).at(startCol);
    
    char targetChar;
    bool isOpen;
    
    switch (currentChar) {
        case '(': targetChar = ')'; isOpen = true;  break;
        case '[': targetChar = ']'; isOpen = true;  break;
        case '{': targetChar = '}'; isOpen = true;  break;
        case ')': targetChar = '('; isOpen = false; break;
        case ']': targetChar = '['; isOpen = false; break;
        case '}': targetChar = '{'; isOpen = false; break;

        // not on a bracket
        default: return false;
    }
    
    int depth = 1;
    if (isOpen) {
        // Search forward for matching bracket
        for (int line = startLine; line < lines; ++line) {
            const std::string& lineOfText = buffer.at(line);
            int lineLen = lineOfText.size();
            
            // start after initial position on first line, 0 on subsequent lines
            int col = (line == startLine) ? startCol + 1 : 0;
            
            for (int i = col; i < lineLen; ++i) {
                char c = lineOfText.at(i);
                if (c == currentChar) ++depth;
                else if (c == targetChar) {
                    --depth;
                    if (depth == 0) return true;
                }
            }
        }
    } else {
        // Search backward for matching bracket
        for (int line = startLine; line >= 0; --line) {
            const std::string& lineOfText = buffer.at(line);
            int lineLen = lineOfText.size();
            
            // start before initial position on first line, end of line on subsequent lines
            int col = (line == startLine) ? startCol - 1 : lineLen - 1;
            
            for (int i = col; i >= 0; --i) {
                char c = lineOfText.at(i);
                if (c == currentChar) ++depth;
                else if (c == targetChar) {
                    --depth;
                    if (depth == 0) return true;
                }
            }
        }
    }
    
    // No matching bracket found, return false
    return false;
}


std::vector<Token> SyntaxHighlighter::tokenizeLine(const std::string& line, bool inBlockComment, bool& outBlockComment) const {
    std::vector<Token> tokens; // make sure every char is covered by one token
    int len = static_cast<int>(line.size());
    int i = 0;
    outBlockComment = inBlockComment;

    while (i < len) {
        char c = line.at(i);

        // If we're inside a block comment, look for */
        if (outBlockComment) {
            int startIdx = i;
            while (i < len) {
                if (line.at(i) == '*' && i + 1 < len && line.at(i + 1) == '/') {
                    i += 2;
                    outBlockComment = false;
                    break;
                }
                ++i;
            }
            tokens.push_back(Token{startIdx, i - startIdx, TokenKind::COMMENT});
            continue;
        }

        // spaces
        if (isSpace(c)) {
            int consSpaces = 0;
            // skip any consecutive whitespace
            while (i < len && isSpace(line.at(i))) {
                ++i;
                ++consSpaces;
            }
            // add to token list
            tokens.push_back(Token{i - consSpaces, consSpaces, TokenKind::NORMAL});
        }

        // preprocessor
        else if (c == '#') {
            int startIdx = i;
            // scan till space
            while (i < len && !isSpace(line.at(i))) ++i;

            // assume the rest of the line is preprocessor
            tokens.push_back(Token{startIdx, i - startIdx, TokenKind::PREPROCESSOR});
        }
        
        // keywords & identifiers
        else if (isIdentifierStart(c)) {
            int startIdx = i;
            while (i < len && isIdentifierChar(line.at(i))) ++i;

            std::string word = line.substr(startIdx, i - startIdx);
            TokenKind kind = (keywords.find(word) != keywords.end()) ? TokenKind::KEYWORD : TokenKind::IDENTIFIER;
            tokens.push_back(Token{startIdx, i - startIdx, kind});
        }

        // numbers
        else if (isUpToHexDigit(c)) {
            int startIdx = i;
            while (i < len && isUpToHexDigit(line.at(i))) ++i;
            tokens.push_back(Token{startIdx, i - startIdx, TokenKind::NUMBER});
        }

        // single char
        else if (c == '\'') {
            int startIdx = i;
            ++i;
            while (i < len && line.at(i) != '\'') ++i;
            if (i < len && line.at(i) == '\'') ++i;
            tokens.push_back(Token{startIdx, i - startIdx, TokenKind::STRING});
        }

        // strings
        else if (c == '"') {
            int startIdx = i;
            ++i;
            while (i < len && line.at(i) != '"') ++i;
            if (i < len && line.at(i) == '"') ++i;
            tokens.push_back(Token{startIdx, i - startIdx, TokenKind::STRING});
        }

        // block comment start /*
        else if (c == '/' && i + 1 < len && line.at(i + 1) == '*') {
            int startIdx = i;
            i += 2;
            outBlockComment = true;
            // Look for */ on same line
            while (i < len) {
                if (line.at(i) == '*' && i + 1 < len && line.at(i + 1) == '/') {
                    i += 2;
                    outBlockComment = false;
                    break;
                }
                ++i;
            }
            tokens.push_back(Token{startIdx, i - startIdx, TokenKind::COMMENT});
        }

        // line comment
        else if (c == '/' && i + 1 < len && line.at(i + 1) == '/') {
            int startIdx = i;
            i = len;
            tokens.push_back(Token{startIdx, i - startIdx, TokenKind::COMMENT});
        }

        // bracket
        else if (isBracket(c)) {
            TokenKind kind = TokenKind::BRACKET;
            tokens.push_back(Token{i, 1, kind});
            ++i;
        }

        // anything else
        else {
            tokens.push_back(Token{i, 1, TokenKind::NORMAL});
            ++i;
        }
    }

    // check to ensure that every character is covered by a single token
    int coveredChars = 0;
    for (const Token& token : tokens) coveredChars += token.length;
    if (coveredChars != len) {
        // something went wrong
        throw std::runtime_error("Tokenization error: not all characters covered");
    }
    
    return tokens;
}


std::vector<std::vector<Token>> SyntaxHighlighter::tokenizeDocument(const std::vector<std::string>& lines) const {
    int numLines = static_cast<int>(lines.size());
    std::vector<std::vector<Token>> result(numLines);
    
    bool inBlockComment = false;
    for (int line = 0; line < numLines; ++line) {
        result.at(line) = tokenizeLine(lines.at(line), inBlockComment, inBlockComment);
    }

    // Flag mismatched brackets
    for (int line = 0; line < numLines; ++line) {
        std::vector<Token>& tokens = result.at(line);
        for (Token& token : tokens) {
            if (token.kind == TokenKind::BRACKET) {
                if (!hasMatchingParen(lines, line, token.start)) {
                    token.kind = TokenKind::MISMATCHED_BRACKET;
                }
            }
        }
    }
    return result;
}