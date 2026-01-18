#include "CLIUtils.h"
#include <algorithm>
#include <sstream>
#include <sys/ioctl.h>
#include <unistd.h>

std::pair<int, int> getTerminalSize() {
    struct winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) {
        return {24, 80}; // Fallback
    }
    return {w.ws_row, w.ws_col};
}

void TableFormatter::addHeader(const std::vector<std::string>& h) {
    headers = h;
    // initial widths, will recalculate in print()
}

// Helper to strip ANSI codes for length calculation
size_t visibleLength(const std::string& s) {
    size_t len = 0;
    bool in_escape = false;
    for (char c : s) {
        if (c == '\033') in_escape = true;
        if (!in_escape) len++;
        if (in_escape && c == 'm') in_escape = false;
    }
    return len;
}

void TableFormatter::addRow(const std::vector<std::string>& row) {
    rows.push_back(row);
}

void TableFormatter::updateWidths(const std::vector<std::string>& row) {
    // No-op, we calculate before printing now
}


void TableFormatter::print() {
    auto [term_rows, term_cols] = getTerminalSize();
    
    // Calculate max widths for each column based on content
    // But constrain total width to term_cols
    if (headers.empty() && rows.empty()) return;

    size_t num_cols = headers.size();
    if (num_cols == 0 && !rows.empty()) num_cols = rows[0].size();
    
    std::vector<size_t> max_widths(num_cols, 0);
    
    auto updateMax = [&](const std::vector<std::string>& r) {
        for(size_t i=0; i<r.size() && i<num_cols; ++i) {
            size_t len = visibleLength(r[i]);
            if(len > max_widths[i]) max_widths[i] = len;
        }
    };
    
    updateMax(headers);
    for(const auto& r : rows) updateMax(r);

    // Dynamic adjustment:
    // Fixed columns: File (0), Line (1). Variable: Content (2).
    // This is specific to our use case (hacky, but requested "adjust to screen").
    // A generic solution would distribute remainder.
    
    size_t used = 4; // borders | | | |
    for(size_t w : max_widths) used += w + 2; // padding
    
    if (used > (size_t)term_cols && num_cols >= 3) {
        // Shrink last column (Content)
        int diff = used - term_cols;
        if (max_widths.back() > (size_t)diff + 10) { // ensure min width
            max_widths.back() -= diff;
        } else {
            max_widths.back() = 10; // min width
        }
    }
    column_widths = max_widths;

    printSeparator();
    if (!headers.empty()) {
        printRow(headers, true);
        printSeparator();
    }
    
    int lines_printed = 4; // header overhead
    for (const auto& row : rows) {
        printRow(row);
        lines_printed++;
        
        if (lines_printed >= term_rows - 2) {
            std::cout << "--- Press Enter to continue ---\r";
            std::cin.get();
            lines_printed = 0;
            // optional: reprint header
        }
    }
    printSeparator();
}

void TableFormatter::printSeparator() {
    std::cout << "+";
    for (size_t w : column_widths) {
        std::string dash(w + 2, '-');
        std::cout << dash << "+";
    }
    std::cout << "\n";
}

void TableFormatter::printRow(const std::vector<std::string>& row, bool isHeader) {
    std::cout << "|";
    for (size_t i = 0; i < row.size(); ++i) {
        std::string cell = (i < row.size()) ? row[i] : "";
        size_t vLEN = visibleLength(cell);
        
        size_t width = (i < column_widths.size()) ? column_widths[i] : 10;
        
        // Disable truncation to show full content
        // if (vLEN > width) {
        //     cell = cell.substr(0, width - 3) + "..." + Color::RESET;
        //     vLEN = visibleLength(cell); 
        // }
        
        size_t pad = (width >= vLEN) ? width - vLEN : 0;
        
        if (isHeader) std::cout << Color::BOLD;
        std::cout << " " << cell << std::string(pad, ' ') << " ";
        if (isHeader) std::cout << Color::RESET;
        std::cout << "|";
    }
    std::cout << "\n";
}


std::string highlightTerm(const std::string& text, const std::string& term, const std::string& color) {
    std::string result = "";
    std::string text_lower = text;
    std::string term_lower = term;
    std::transform(text_lower.begin(), text_lower.end(), text_lower.begin(), ::tolower);
    std::transform(term_lower.begin(), term_lower.end(), term_lower.begin(), ::tolower);

    size_t pos = 0;
    size_t found = text_lower.find(term_lower, pos);
    
    while (found != std::string::npos) {
        result += text.substr(pos, found - pos);
        result += color + text.substr(found, term.length()) + Color::RESET;
        pos = found + term.length();
        found = text_lower.find(term_lower, pos);
    }
    result += text.substr(pos);
    return result;
}
