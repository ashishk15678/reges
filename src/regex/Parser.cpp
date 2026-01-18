#include "Parser.h"
#include <iostream>

std::shared_ptr<RegexNode> Parser::parse(const std::string& pattern) {
    input = pattern;
    pos = 0;
    return parseExpression();
}

char Parser::peek() {
    if (pos >= input.length()) return 0;
    return input[pos];
}

char Parser::consume() {
    return input[pos++];
}

bool Parser::match(char c) {
    if (peek() == c) {
        consume();
        return true;
    }
    return false;
}

std::shared_ptr<RegexNode> Parser::parseExpression() {
    auto left = parseTerm();
    while (match('|')) {
        auto right = parseTerm();
        left = std::make_shared<BinaryNode>(RegexNodeType::Union, left, right);
    }
    return left;
}

std::shared_ptr<RegexNode> Parser::parseTerm() {
    auto left = parseFactor();
    // Concatenation is implicit, check for start of next factor
    while (peek() != 0 && peek() != '|' && peek() != ')') {
        auto right = parseFactor();
        left = std::make_shared<BinaryNode>(RegexNodeType::Concat, left, right);
    }
    return left;
}

std::shared_ptr<RegexNode> Parser::parseFactor() {
    auto node = parseAtom();
    if (match('*')) {
        node = std::make_shared<UnaryNode>(RegexNodeType::Star, node);
    }
    return node;
}

std::shared_ptr<RegexNode> Parser::parseAtom() {
    if (match('(')) {
        auto node = parseExpression();
        match(')'); // Expect closing parenthesis
        return node;
    }
    
    char c = consume();
    if (c == 0) return std::make_shared<EmptyStringNode>(); // Should probably error or handle end
    return std::make_shared<CharNode>(c);
}
