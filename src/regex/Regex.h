#ifndef REGEX_H
#define REGEX_H

#include <string>

class Regex {
public:
    virtual ~Regex() = default;
    virtual bool compile(const std::string& pattern) = 0;
    virtual bool match(const std::string& text) = 0;
};

#endif // REGEX_H
