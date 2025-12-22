export module syntax_highlighter;

#ifdef __INTELLISENSE__
#include <unordered_set>
#include <string>
#include <vector>
#else
import <unordered_set>;
import <string>;
import <vector>;
#endif

export enum class TokenKind {
    NORMAL,
    KEYWORD,
    NUMBER,
    STRING,
    IDENTIFIER,
    COMMENT,
    PREPROCESSOR,
    BRACKET,
    MISMATCHED_BRACKET,
};


export struct Token {
    int start;
    int length;
    TokenKind kind;
};


/**
 * This class provides syntax highlighting for C++ code.
 */
export class SyntaxHighlighter {
    std::unordered_set<std::string> keywords;
    std::unordered_set<std::string> preprocessor_directives;

    std::vector<Token> tokenizeLine(const std::string& line, bool inBlockComment, bool& outBlockComment) const;
    

public:
    SyntaxHighlighter();
    std::vector<std::vector<Token>> tokenizeDocument(const std::vector<std::string>& lines) const;
};
