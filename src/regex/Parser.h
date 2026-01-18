#ifndef REGEX_PARSER_H
#define REGEX_PARSER_H

#include "RegexAST.h"
#include <string>
#include <memory>

class Parser {
public:
    std::shared_ptr<RegexNode> parse(const std::string& pattern);

private:
    std::string input;
    size_t pos;

    char peek();
    char consume();
    bool match(char c);

    std::shared_ptr<RegexNode> parseExpression();
    std::shared_ptr<RegexNode> parseTerm();
    std::shared_ptr<RegexNode> parseFactor();
    std::shared_ptr<RegexNode> parseAtom();
};

#endif // REGEX_PARSER_H
