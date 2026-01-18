#include "FileIdentifier.h"
#include <fstream>
#include <vector>
#include <iostream>

FileType FileIdentifier::identify(const std::string& filepath) {
    std::ifstream file(filepath, std::ios::binary);
    if (!file.is_open()) {
        return FileType::UNKNOWN;
    }

    // Read first 512 bytes
    std::vector<char> buffer(512);
    file.read(buffer.data(), buffer.size());
    size_t bytesRead = file.gcount();
    buffer.resize(bytesRead);

    if (is_binary(buffer)) {
        return FileType::BINARY;
    }

    return FileType::TEXT;
}

bool FileIdentifier::is_binary(const std::vector<char>& buffer) {
    for (char c : buffer) {
        if (c == 0) return true; // Null byte usually means binary
    }
    return false;
}
