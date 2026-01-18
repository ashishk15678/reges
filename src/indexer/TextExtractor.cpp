#include "TextExtractor.h"
#include <fstream>
#include <sstream>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

std::string TextExtractor::extract(const std::string& filepath) {
    FileType type = FileIdentifier::identify(filepath);
    
    if (type == FileType::TEXT) {
        // Use mmap for faster reading
        int fd = open(filepath.c_str(), O_RDONLY);
        if (fd == -1) return "";
        
        struct stat sb;
        if (fstat(fd, &sb) == -1) {
            close(fd);
            return "";
        }
        
        if (sb.st_size == 0) {
            close(fd);
            return "";
        }
        
        char* mapped = static_cast<char*>(mmap(nullptr, sb.st_size, PROT_READ, MAP_PRIVATE, fd, 0));
        if (mapped == MAP_FAILED) {
            close(fd);
            return "";
        }
        
        std::string content(mapped, sb.st_size);
        munmap(mapped, sb.st_size);
        close(fd);
        return content;
    }
    
    // For binary, we could run 'strings' or specialized parsers.
    return "";
}
