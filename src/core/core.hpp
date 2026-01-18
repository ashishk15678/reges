
#include <cstddef>
#include <string>

class MagicSniffer {
  bool loadDatabase(const std::string &dbFile);
  std::string identify(const std::string &targetFile) ;
};
