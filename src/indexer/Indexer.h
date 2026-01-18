#ifndef INDEXER_H
#define INDEXER_H

#include "TrigramIndex.h"
#include <string>
#include <vector>
#include <filesystem>
#include <future>

struct QueryResult {
    std::string filepath;
    int line_number;
    std::string line_content;
};

class Indexer {
public:
    Indexer() = default;
    
    void indexDirectory(const std::string& path);
    
    // Updated query to return detailed results
    std::vector<QueryResult> query(const std::string& term);
    std::vector<QueryResult> queryRegex(const std::string& pattern);
    
    // Persistence
    void saveIndex(const std::string& index_file);
    void loadIndex(const std::string& index_file);

private:
    TrigramIndex trigram_index;
    
    // Helper to find lines in a file matching term
    std::vector<QueryResult> searchInFile(const std::string& filepath, const std::string& term);
    std::vector<QueryResult> searchInFileRegex(const std::string& filepath, const std::string& pattern);
    
    // Check if file needs reindexing
    bool needsReindex(const std::string& filepath);
};

#endif // INDEXER_H
