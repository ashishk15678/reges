#ifndef REGEX_AST_H
#define REGEX_AST_H

#include <memory>
#include <string>

enum class RegexNodeType {
    EmptySet,
    EmptyString,
    Char,
    Concat,
    Union,
    Star
};

struct RegexNode {
    RegexNodeType type;
    virtual ~RegexNode() = default;
};

struct CharNode : RegexNode {
    char c;
    CharNode(char c) : c(c) { type = RegexNodeType::Char; }
};

struct UnaryNode : RegexNode {
    std::shared_ptr<RegexNode> child;
    UnaryNode(RegexNodeType t, std::shared_ptr<RegexNode> c) : child(c) { type = t; }
};

struct BinaryNode : RegexNode {
    std::shared_ptr<RegexNode> left;
    std::shared_ptr<RegexNode> right;
    BinaryNode(RegexNodeType t, std::shared_ptr<RegexNode> l, std::shared_ptr<RegexNode> r) 
        : left(l), right(r) { type = t; }
};

// Singleton nodes
struct EmptySetNode : RegexNode {
    EmptySetNode() { type = RegexNodeType::EmptySet; }
};
struct EmptyStringNode : RegexNode {
    EmptyStringNode() { type = RegexNodeType::EmptyString; }
};

#endif // REGEX_AST_H
