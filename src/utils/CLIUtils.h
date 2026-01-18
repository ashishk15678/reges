#ifndef CLI_UTILS_H
#define CLI_UTILS_H

#include <string>
#include <vector>
#include <iostream>
#include <iomanip>

namespace Color {
    // ... existing colors ...
    const std::string RESET   = "\033[0m";
    const std::string RED     = "\033[31m";
    const std::string GREEN   = "\033[32m";
    const std::string YELLOW  = "\033[33m";
    const std::string BLUE    = "\033[34m";
    const std::string MAGENTA = "\033[35m";
    const std::string CYAN    = "\033[36m";
    const std::string BOLD    = "\033[1m";
}

// Returns {rows, cols}
std::pair<int, int> getTerminalSize();

class TableFormatter {
public:
    void addHeader(const std::vector<std::string>& headers);
    void addRow(const std::vector<std::string>& row);
    void print();

private:
    std::vector<std::string> headers;
    std::vector<std::vector<std::string>> rows;
    std::vector<size_t> column_widths;

    void updateWidths(const std::vector<std::string>& row);
    void printSeparator();
    void printRow(const std::vector<std::string>& row, bool isHeader = false);
};

// Helper to highlight a term within a string
std::string highlightTerm(const std::string& text, const std::string& term, const std::string& color = Color::RED);

#endif // CLI_UTILS_H
