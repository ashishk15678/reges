#ifndef DERIVATIVE_REGEX_H
#define DERIVATIVE_REGEX_H

#include "Regex.h"
#include "RegexAST.h"
#include <memory>

class DerivativeRegex : public Regex {
public:
    virtual bool compile(const std::string& pattern) override;
    virtual bool match(const std::string& text) override;

    // Public for testing/debug, or private
    static std::shared_ptr<RegexNode> derive(std::shared_ptr<RegexNode> node, char c);
    static bool nullable(std::shared_ptr<RegexNode> node);

private:
    std::shared_ptr<RegexNode> root;
};

#endif // DERIVATIVE_REGEX_H
