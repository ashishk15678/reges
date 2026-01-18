#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct MagicEntry {
  size_t offset;
  std::string hexSig;
  std::string description;
};

class MagicSniffer {
private:
  std::vector<MagicEntry> database;

  // Helper to convert hex string to byte vector
  std::vector<unsigned char> hexToBytes(const std::string &hex) {
    std::vector<unsigned char> bytes;
    for (size_t i = 0; i < hex.length(); i += 2) {
      std::string byteString = hex.substr(i, 2);
      unsigned char byte = (unsigned char)strtol(byteString.c_str(), NULL, 16);
      bytes.push_back(byte);
    }
    return bytes;
  }

public:
  // Load the "magic.mgc" (our text version)
  bool loadDatabase(const std::string &dbFile) {
    std::ifstream file(dbFile);
    if (!file.is_open())
      return false;

    std::string line;
    while (std::getline(file, line)) {
      if (line.empty())
        continue;
      std::stringstream ss(line);
      MagicEntry entry;
      ss >> entry.offset >> entry.hexSig >> entry.description;
      database.push_back(entry);
    }
    return true;
  }

  std::string identify(const std::string &targetFile) {
    std::ifstream file(targetFile, std::ios::binary);
    if (!file)
      return "Error: Cannot open file";

    for (const auto &entry : database) {
      // Move to the specified offset
      file.seekg(entry.offset, std::ios::beg);

      std::vector<unsigned char> signature = hexToBytes(entry.hexSig);
      std::vector<unsigned char> fileHeader(signature.size());

      file.read(reinterpret_cast<char *>(fileHeader.data()), signature.size());

      if (file.gcount() == signature.size() && fileHeader == signature) {
        return entry.description;
      }
    }
    return "Unknown_Format";
  }
};

int main() {
  MagicSniffer sniffer;

  // 1. Load the definitions
  if (!sniffer.loadDatabase("../magic.txt")) {
    std::cerr << "Failed to load magic.txt" << std::endl;
    return 1;
  }

  // 2. Identify a file
  // Replace "test.png" with a path to a real file on your machine
  std::string result = sniffer.identify("Makefile");
  std::cout << "File Type: " << result << std::endl;

  return 0;
}
