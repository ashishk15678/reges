#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <fstream> // Added for std::ifstream
#include "utils/CLIUtils.h"
#include "indexer/Indexer.h"
#include "regex/DerivativeRegex.h"

void printUsage() {
    std::cout << "Usage:\n"
              << "  reges index <directory>     - Index a directory\n"
              << "  reges query                 - Query the index\n"
              << "  reges join <directory> <term1> <term2>\n"
              << "  reges unique <filepath>\n"
              << "  reges test-regex <pattern> <text>\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage();
        return 1;
    }

    std::string command = argv[1];
    static Indexer indexer;
    const std::string INDEX_FILE = "index.dat";

    if (command == "index") {
        if (argc < 3) {
            std::cout << Color::RED << "Please provide directory to index." << Color::RESET << "\n";
            return 1;
        }
        std::string dir = argv[2];
        
        // Try to load existing index
        std::cout << Color::CYAN << "Loading existing index..." << Color::RESET << "\n";
        indexer.loadIndex(INDEX_FILE);
        
        std::cout << Color::CYAN << "Indexing " << dir << "..." << Color::RESET << "\n";
        indexer.indexDirectory(dir);
        
        std::cout << Color::CYAN << "Saving index..." << Color::RESET << "\n";
        indexer.saveIndex(INDEX_FILE);
        
        std::cout << Color::GREEN << "Done." << Color::RESET << "\n";
        
        // Interactive query loop after indexing
        std::cout << "\nEntering interactive query mode (" << Color::RED << "Ctrl+C" << Color::RESET << " to exit):\n";
        std::string term;
        while (true) {
            std::cout << Color::YELLOW << "> " << Color::RESET;
            if (!(std::cin >> term)) break;
            
            auto results = indexer.query(term);
            std::cout << "Found " << Color::BOLD << results.size() << Color::RESET << " match(es):\n";
            
            if (!results.empty()) {
                TableFormatter table;
                table.addHeader({"File", "Line", "Content"});
                
                for (const auto& res : results) {
                    std::string highlighted_content = highlightTerm(res.line_content, term, Color::RED + Color::BOLD);
                    table.addRow({res.filepath, std::to_string(res.line_number), highlighted_content});
                }
                table.print();
            }
        }
    } else if (command == "query") {
        // Load index and query
        std::cout << Color::CYAN << "Loading index..." << Color::RESET << "\n";
        indexer.loadIndex(INDEX_FILE);
        
        std::cout << "Enter search term (" << Color::RED << "Ctrl+C" << Color::RESET << " to exit):\n";
        std::cout << Color::YELLOW << "Tip: Use /r <pattern> for regex search" << Color::RESET << "\n";
        std::string input;
        while (true) {
            std::cout << Color::YELLOW << "> " << Color::RESET;
            std::getline(std::cin, input);
            if (input.empty()) break;
            
            bool is_regex = false;
            std::string search_term = input;
            
            // Check for /r prefix for regex mode
            if (input.size() > 3 && input.substr(0, 3) == "/r ") {
                is_regex = true;
                search_term = input.substr(3);
            }
            
            std::vector<QueryResult> results;
            if (is_regex) {
                std::cout << Color::MAGENTA << "[Regex Mode]" << Color::RESET << " ";
                results = indexer.queryRegex(search_term);
            } else {
                results = indexer.query(search_term);
            }
            
            std::cout << "Found " << Color::BOLD << results.size() << Color::RESET << " match(es):\n";
            
            if (!results.empty()) {
                TableFormatter table;
                table.addHeader({"File", "Line", "Content"});
                
                for (const auto& res : results) {
                    std::string content = res.line_content;
                    if (!is_regex) {
                        content = highlightTerm(content, search_term, Color::RED + Color::BOLD);
                    }
                    table.addRow({res.filepath, std::to_string(res.line_number), content});
                }
                table.print();
            }
        }
    } else if (command == "join") {
        if (argc < 5) {
            std::cout << "Usage: reges join <directory> <term1> <term2>\n";
            return 1;
        }
        std::string dir = argv[2];
        std::string index_msg = "Indexing " + dir + "...\n";
        std::cout << index_msg;
        indexer.indexDirectory(dir);

        std::string term1 = argv[3];
        std::string term2 = argv[4];
        
        // Find files containing BOTH terms
        auto r1 = indexer.query(term1);
        auto r2 = indexer.query(term2);
        
        std::set<std::string> files1;
        for (const auto& r : r1) files1.insert(r.filepath);
        
        std::set<std::string> intersection;
        for (const auto& r : r2) {
            if (files1.count(r.filepath)) {
                intersection.insert(r.filepath);
            }
        }
        
        std::cout << "Files containing both '" << term1 << "' and '" << term2 << "':\n";
        for (const auto& f : intersection) {
            std::cout << f << "\n";
        }

    } else if (command == "unique") {
        if (argc < 3) {
            std::cout << "Usage: reges unique <filepath>\n";
            return 1;
        }
        std::string filepath = argv[2];
        std::ifstream file(filepath);
        if (!file) {
            std::cout << "Could not open " << filepath << "\n";
            return 1;
        }
        
        std::set<std::string> unique_lines;
        std::string line;
        while (std::getline(file, line)) {
            unique_lines.insert(line);
        }
        
        std::cout << "Unique lines in " << filepath << ":\n";
        for (const auto& l : unique_lines) {
            std::cout << l << "\n";
        }

    } else if (command == "test-regex") {
        if (argc < 4) {
            std::cout << "Usage: test-regex <pattern> <text>\n";
            return 1;
        }
        std::string pattern = argv[2];
        std::string text = argv[3];
        
        DerivativeRegex dr;
        if (!dr.compile(pattern)) {
            std::cout << "Invalid pattern.\n";
            return 1;
        }
        
        bool match = dr.match(text);
        std::cout << "Match: " << (match ? "YES" : "NO") << "\n";
    } else {
        printUsage();
    }

    return 0;
}
