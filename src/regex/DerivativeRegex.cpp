#include "DerivativeRegex.h"
#include "Parser.h"
#include <iostream>

// Helper to check precise type
template<typename T>
bool isType(std::shared_ptr<RegexNode> node) {
    return std::dynamic_pointer_cast<T>(node) != nullptr;
}

bool DerivativeRegex::compile(const std::string& pattern) {
    Parser parser;
    root = parser.parse(pattern);
    return root != nullptr;
}

bool DerivativeRegex::match(const std::string& text) {
    auto current = root;
    for (char c : text) {
        current = derive(current, c);
        // Optimization: if current is EmptySet, it will never match
        if (current->type == RegexNodeType::EmptySet) return false;
    }
    return nullable(current);
}

bool DerivativeRegex::nullable(std::shared_ptr<RegexNode> node) {
    switch (node->type) {
        case RegexNodeType::EmptySet: return false;
        case RegexNodeType::EmptyString: return true;
        case RegexNodeType::Char: return false;
        case RegexNodeType::Star: return true;
        case RegexNodeType::Union: {
            auto bn = std::static_pointer_cast<BinaryNode>(node);
            return nullable(bn->left) || nullable(bn->right);
        }
        case RegexNodeType::Concat: {
            auto bn = std::static_pointer_cast<BinaryNode>(node);
            return nullable(bn->left) && nullable(bn->right);
        }
    }
    return false;
}

std::shared_ptr<RegexNode> DerivativeRegex::derive(std::shared_ptr<RegexNode> node, char c) {
    switch (node->type) {
        case RegexNodeType::EmptySet:
        case RegexNodeType::EmptyString:
            return std::make_shared<EmptySetNode>();
            
        case RegexNodeType::Char: {
            auto cn = std::static_pointer_cast<CharNode>(node);
            if (cn->c == c) return std::make_shared<EmptyStringNode>();
            return std::make_shared<EmptySetNode>();
        }
        
        case RegexNodeType::Union: {
            auto bn = std::static_pointer_cast<BinaryNode>(node);
            auto dLeft = derive(bn->left, c);
            auto dRight = derive(bn->right, c);
            
            // Simplification: Union with EmptySet is the other
            if (dLeft->type == RegexNodeType::EmptySet) return dRight;
            if (dRight->type == RegexNodeType::EmptySet) return dLeft;
            
            return std::make_shared<BinaryNode>(RegexNodeType::Union, dLeft, dRight);
        }
        
        case RegexNodeType::Concat: {
            auto bn = std::static_pointer_cast<BinaryNode>(node);
            auto dLeft = derive(bn->left, c);
            auto newLeft = std::make_shared<BinaryNode>(RegexNodeType::Concat, dLeft, bn->right);
            
            if (nullable(bn->left)) {
                auto dRight = derive(bn->right, c);
                // Union(newLeft, dRight)
                // Need to re-apply union simplification here strictly speaking, but okay.
                return std::make_shared<BinaryNode>(RegexNodeType::Union, newLeft, dRight);
            } else {
                return newLeft;
            }
        }
        
        case RegexNodeType::Star: {
            auto un = std::static_pointer_cast<UnaryNode>(node);
            auto dChild = derive(un->child, c);
            // D(A*) = D(A) A*
            return std::make_shared<BinaryNode>(RegexNodeType::Concat, dChild, node);
        }
    }
    return std::make_shared<EmptySetNode>();
}
