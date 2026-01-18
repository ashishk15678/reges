#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

enum Node_Type {
  STAR,
  CONCATENATION,
  EMPTY_STR,
  EMPTY_SET,
  LITERAL,
  UNION,
};
struct Node;
using NodePtr = std::shared_ptr<Node>;

struct Node {
  Node_Type type;
  char c;
  NodePtr left, right;
  // constructor
  Node(Node_Type t, char ch = 0, NodePtr left = nullptr,
       NodePtr right = nullptr)
      : type(t), c(ch), left(left), right(right) {}
};

class Regex {
private:
  enum PatternMatchScheme {
    DFA = 0,
    NFA = 1,
  };

  char *stringToMatch = NULL;
  PatternMatchScheme schemeUsed = DFA;

  // DFS based
  std::pmr::vector<char[]> NFA_match() {}

  // BFS based
  std::pmr::vector<char[]> DFA_match() {}

public:
  Regex(char *string, PatternMatchScheme scheme) {
    stringToMatch = string;
    schemeUsed = scheme;
  };

  std::pmr::vector<char[]> match(char *pattern) {
    return std::pmr::vector<char>();
  }
};

class RegexEngine {
private:
  std::unordered_map<std::string, NodePtr> cache;
  NodePtr _emptySet;
  NodePtr _emptyStr;

public:
  _emptySet;
};
