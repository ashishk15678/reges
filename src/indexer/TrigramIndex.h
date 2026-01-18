#ifndef TRIGRAM_INDEX_H
#define TRIGRAM_INDEX_H

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <cstdint>
#include <mutex>

class TrigramIndex {
public:
    void addFile(const std::string& filepath);
    std::vector<std::string> query(const std::string& search_term);
    void save(const std::string& index_file);
    void load(const std::string& index_file);

    // Thread-safe insertion of pre-computed data
    void insert(const std::string& filepath, const std::unordered_set<uint32_t>& trigrams);

private:
    uint32_t packTrigram(const char* ptr);
    
    std::mutex mtx; // Protects index and file_paths
    
    // Maps trigram (packed as int) to list of file IDs containing it
    std::unordered_map<uint32_t, std::vector<int>> index;
    
    // Maps file ID to filepath
    std::vector<std::string> file_paths;
    
    // Track file modification times for incremental indexing
    std::unordered_map<std::string, time_t> file_mtimes;
};

#endif // TRIGRAM_INDEX_H
