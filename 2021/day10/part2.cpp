#include <algorithm>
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
  std::vector<std::pair<char, char>> matching = {
      {')', '('}, {']', '['}, {'}', '{'}, {'>', '<'}};
  std::string line;
  std::vector<size_t> scores;
  while (input >> line) {
    std::vector<char> row;
    bool corrupted = false;
    for (char c : line) {
      auto it = std::find_if(
          matching.begin(), matching.end(),
          [c](const std::pair<char, char>& p) { return p.first == c; });
      if (it == matching.end()) {
        row.push_back(c);
        continue;
      }
      char open = row.back();
      row.pop_back();
      if (open != it->second) {
        corrupted = true;
        break;
      }
    }
    if (!corrupted) {
      size_t line_score = 0;
      while (!row.empty()) {
        char open = row.back();
        row.pop_back();
        auto it = std::find_if(matching.begin(), matching.end(),
                               [open](const std::pair<char, char>& p) {
                                 return p.second == open;
                               });
        line_score = line_score * 5 + std::distance(matching.begin(), it) + 1;
      }
      scores.push_back(line_score);
    }
  }
  std::sort(scores.begin(), scores.end());
  std::cout << "Score: " << scores[scores.size() / 2] << "\n";
}
