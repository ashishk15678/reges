#ifndef FILE_IDENTIFIER_H
#define FILE_IDENTIFIER_H

#include <string>
#include <vector>

enum class FileType {
    TEXT,
    BINARY,
    UNKNOWN
};

class FileIdentifier {
public:
    static FileType identify(const std::string& filepath);
    static bool is_binary(const std::vector<char>& buffer);
};

#endif // FILE_IDENTIFIER_H
