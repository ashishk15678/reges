#include "Indexer.h"
#include "../regex/DerivativeRegex.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <sys/stat.h>

namespace fs = std::filesystem;

void Indexer::indexDirectory(const std::string& path) {
    if (!fs::exists(path)) {
        std::cerr << "Path does not exist: " << path << std::endl;
        return;
    }

    std::vector<std::future<void>> futures;
    const size_t MAX_CONCURRENT_TASKS = 64;

    for (const auto& entry : fs::recursive_directory_iterator(path)) {
        if (entry.is_regular_file()) {
            std::string filepath = entry.path().string();
            
            // Skip if file hasn't changed
            if (!needsReindex(filepath)) continue;
            
            futures.push_back(std::async(std::launch::async, [this, filepath]() {
                trigram_index.addFile(filepath);
            }));
            
            if (futures.size() >= MAX_CONCURRENT_TASKS) {
                for (auto& f : futures) f.wait();
                futures.clear();
            }
        }
    }
    for (auto& f : futures) f.wait();
}

bool Indexer::needsReindex(const std::string& filepath) {
    struct stat sb;
    if (stat(filepath.c_str(), &sb) == -1) return true;
    
    // Check against stored mtime in trigram_index
    // For now, always reindex (full implementation would check trigram_index.file_mtimes)
    // This requires exposing file_mtimes or adding a method to TrigramIndex
    return true; // Simplified: always reindex for now
}

void Indexer::saveIndex(const std::string& index_file) {
    trigram_index.save(index_file);
}

void Indexer::loadIndex(const std::string& index_file) {
    trigram_index.load(index_file);
}

std::vector<QueryResult> Indexer::query(const std::string& term) {
    std::vector<std::string> candidates = trigram_index.query(term);
    std::vector<QueryResult> results;
    std::mutex results_mutex;

    std::vector<std::future<void>> futures;
    // Parallel verification
    for (const auto& file : candidates) {
        futures.push_back(std::async(std::launch::async, [this, file, term, &results, &results_mutex]() {
            auto file_results = searchInFile(file, term);
            if (!file_results.empty()) {
                std::lock_guard<std::mutex> lock(results_mutex);
                results.insert(results.end(), file_results.begin(), file_results.end());
            }
        }));
    }
    for (auto& f : futures) f.wait();
    
    return results;
}

std::vector<QueryResult> Indexer::queryRegex(const std::string& pattern) {
    // For regex, we need to scan all indexed files
    // This is less efficient than trigram filtering, but regex is more flexible
    std::vector<QueryResult> results;
    std::mutex results_mutex;

    std::vector<std::future<void>> futures;
    
    // Get all indexed files from trigram_index
    // Since we don't have a direct accessor, we'll use a workaround:
    // Query for a common trigram to get file list, or iterate filesystem
    // For simplicity, let's re-scan the indexed files
    // In production, TrigramIndex should expose getAllFiles()
    
    // Workaround: scan all files we can find
    // This is not ideal but works for prototype
    for (const auto& entry : fs::recursive_directory_iterator(".")) {
        if (entry.is_regular_file()) {
            std::string filepath = entry.path().string();
            futures.push_back(std::async(std::launch::async, [this, filepath, pattern, &results, &results_mutex]() {
                auto file_results = searchInFileRegex(filepath, pattern);
                if (!file_results.empty()) {
                    std::lock_guard<std::mutex> lock(results_mutex);
                    results.insert(results.end(), file_results.begin(), file_results.end());
                }
            }));
        }
    }
    for (auto& f : futures) f.wait();
    
    return results;
}

std::vector<QueryResult> Indexer::searchInFileRegex(const std::string& filepath, const std::string& pattern) {
    std::vector<QueryResult> matches;
    std::ifstream file(filepath);
    if (!file.is_open()) return matches;

    // Compile regex pattern
    DerivativeRegex regex;
    if (!regex.compile(pattern)) {
        return matches; // Invalid pattern
    }

    std::string line;
    int line_num = 0;

    while (std::getline(file, line)) {
        line_num++;
        if (regex.match(line)) {
            matches.push_back({filepath, line_num, line});
        }
    }
    return matches;
}

std::vector<QueryResult> Indexer::searchInFile(const std::string& filepath, const std::string& term) {
    std::vector<QueryResult> matches;
    std::ifstream file(filepath);
    if (!file.is_open()) return matches;

    std::string line;
    int line_num = 0;
    // Simple case-insensitive match for prototype
    std::string term_lower = term;
    std::transform(term_lower.begin(), term_lower.end(), term_lower.begin(), ::tolower);

    while (std::getline(file, line)) {
        line_num++;
        std::string line_lower = line;
        std::transform(line_lower.begin(), line_lower.end(), line_lower.begin(), ::tolower);
        
        if (line_lower.find(term_lower) != std::string::npos) {
            matches.push_back({filepath, line_num, line});
        }
    }
    return matches;
}
