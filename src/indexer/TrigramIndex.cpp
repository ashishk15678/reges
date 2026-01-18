#include "TrigramIndex.h"
#include "TextExtractor.h"
#include <algorithm>
#include <iostream>
#include <fstream>

uint32_t TrigramIndex::packTrigram(const char* ptr) {
    return (static_cast<uint8_t>(ptr[0]) << 16) | 
           (static_cast<uint8_t>(ptr[1]) << 8) | 
           static_cast<uint8_t>(ptr[2]);
}

void TrigramIndex::addFile(const std::string& filepath) {
    std::string content = TextExtractor::extract(filepath);
    if (content.length() < 3) return;

    // Normalize to lowercase for case-insensitive search
    std::transform(content.begin(), content.end(), content.begin(), ::tolower);

    // Use a set to avoid duplicate trigrams per file (saving space)
    std::unordered_set<uint32_t> file_trigrams;

    for (size_t i = 0; i < content.length() - 2; ++i) {
        uint32_t trigram = packTrigram(&content[i]);
        file_trigrams.insert(trigram);
    }
    
    insert(filepath, file_trigrams);
}

void TrigramIndex::insert(const std::string& filepath, const std::unordered_set<uint32_t>& trigrams) {
    std::lock_guard<std::mutex> lock(mtx);
    int id = file_paths.size();
    file_paths.push_back(filepath);

    for (uint32_t t : trigrams) {
        index[t].push_back(id);
    }
}

std::vector<std::string> TrigramIndex::query(const std::string& search_term) {
    if (search_term.length() < 3) return {};

    std::string term = search_term;
    std::transform(term.begin(), term.end(), term.begin(), ::tolower);

    std::vector<int> candidates;
    bool first = true;

    // AND operation: file must contain ALL trigrams of the search term
    for (size_t i = 0; i < term.length() - 2; ++i) {
        uint32_t trigram = packTrigram(&term[i]);
        
        if (index.find(trigram) == index.end()) {
            return {}; // One trigram missing means no match
        }

        const auto& file_ids = index[trigram];
        
        if (first) {
            candidates = file_ids;
            first = false;
        } else {
            // Intersection
            std::vector<int> intersection;
            size_t p1 = 0, p2 = 0;
            // Note: Efficient intersection requires sorted lists. 
            // Our lists are sorted by insertion order (file ID order), effectively sorted.
            while (p1 < candidates.size() && p2 < file_ids.size()) {
                if (candidates[p1] < file_ids[p2]) {
                    p1++;
                } else if (candidates[p1] > file_ids[p2]) {
                    p2++;
                } else {
                    intersection.push_back(candidates[p1]);
                    p1++;
                    p2++;
                }
            }
            candidates = intersection;
        }
        
        if (candidates.empty()) return {};
    }

    std::vector<std::string> results;
    for (int id : candidates) {
        // Here we verified the FILE contains the trigrams.
        // A *true* regex search would verify the string order/adjacency here.
        // For the "General Querier", returning the list of candidate files is the first step.
        // We could verify the content again here if exact match is required.
        results.push_back(file_paths[id]);
    }
    return results;
}

void TrigramIndex::save(const std::string& index_file) {
    std::ofstream out(index_file, std::ios::binary);
    if (!out) {
        std::cerr << "Failed to save index to " << index_file << std::endl;
        return;
    }

    // Write file_paths
    size_t num_files = file_paths.size();
    out.write(reinterpret_cast<const char*>(&num_files), sizeof(num_files));
    for (const auto& path : file_paths) {
        size_t len = path.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(path.data(), len);
    }

    // Write file_mtimes
    size_t num_mtimes = file_mtimes.size();
    out.write(reinterpret_cast<const char*>(&num_mtimes), sizeof(num_mtimes));
    for (const auto& [path, mtime] : file_mtimes) {
        size_t len = path.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(path.data(), len);
        out.write(reinterpret_cast<const char*>(&mtime), sizeof(mtime));
    }

    // Write index
    size_t num_trigrams = index.size();
    out.write(reinterpret_cast<const char*>(&num_trigrams), sizeof(num_trigrams));
    for (const auto& [trigram, file_ids] : index) {
        out.write(reinterpret_cast<const char*>(&trigram), sizeof(trigram));
        size_t num_ids = file_ids.size();
        out.write(reinterpret_cast<const char*>(&num_ids), sizeof(num_ids));
        out.write(reinterpret_cast<const char*>(file_ids.data()), num_ids * sizeof(int));
    }
}

void TrigramIndex::load(const std::string& index_file) {
    std::ifstream in(index_file, std::ios::binary);
    if (!in) {
        std::cerr << "Index file not found: " << index_file << std::endl;
        return;
    }

    // Read file_paths
    size_t num_files;
    in.read(reinterpret_cast<char*>(&num_files), sizeof(num_files));
    file_paths.resize(num_files);
    for (size_t i = 0; i < num_files; ++i) {
        size_t len;
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        file_paths[i].resize(len);
        in.read(&file_paths[i][0], len);
    }

    // Read file_mtimes
    size_t num_mtimes;
    in.read(reinterpret_cast<char*>(&num_mtimes), sizeof(num_mtimes));
    for (size_t i = 0; i < num_mtimes; ++i) {
        size_t len;
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string path(len, '\0');
        in.read(&path[0], len);
        time_t mtime;
        in.read(reinterpret_cast<char*>(&mtime), sizeof(mtime));
        file_mtimes[path] = mtime;
    }

    // Read index
    size_t num_trigrams;
    in.read(reinterpret_cast<char*>(&num_trigrams), sizeof(num_trigrams));
    for (size_t i = 0; i < num_trigrams; ++i) {
        uint32_t trigram;
        in.read(reinterpret_cast<char*>(&trigram), sizeof(trigram));
        size_t num_ids;
        in.read(reinterpret_cast<char*>(&num_ids), sizeof(num_ids));
        std::vector<int> file_ids(num_ids);
        in.read(reinterpret_cast<char*>(file_ids.data()), num_ids * sizeof(int));
        index[trigram] = file_ids;
    }
}
