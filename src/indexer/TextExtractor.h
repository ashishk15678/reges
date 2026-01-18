#ifndef TEXT_EXTRACTOR_H
#define TEXT_EXTRACTOR_H

#include <string>
#include "FileIdentifier.h"

class TextExtractor {
public:
    // Extracts text content from a file.
    // If it's a binary file, it might try to extract strings or return empty.
    static std::string extract(const std::string& filepath);
};

#endif // TEXT_EXTRACTOR_H
