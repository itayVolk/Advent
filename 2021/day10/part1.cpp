#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>

int main(int argc, char** argv) {
  std::string file = "input.txt";
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [input file]\n";
    return 1;
  } else if (argc == 2) {
    file = argv[1];
  }
  std::ifstream input(file);
  std::unordered_map<char, std::pair<char, size_t>> matching = {
      {')', {'(', 3}},
      {']', {'[', 57}},
      {'}', {'{', 1197}},
      {'>', {'<', 25137}}};
  std::string line;
  size_t score = 0;
  while (input >> line) {
    std::vector<char> row;
    for (char c : line) {
      auto it = matching.find(c);
      if (it == matching.end()) {
        row.push_back(c);
        continue;
      }
      char open = row.back();
      row.pop_back();
      if (open != it->second.first) {
        score += it->second.second;
        break;
      }
    }
  }
  std::cout << "Score: " << score << "\n";
}
