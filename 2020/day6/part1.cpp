#include <fstream>
#include <iostream>
#include <unordered_set>

int main(int argc, char** argv) {
  std::string file = "input.txt";
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [input file]\n";
    return 1;
  } else if (argc == 2) {
    file = argv[1];
  }
  std::ifstream input(file);
  std::string line;
  size_t total_count = 0;
  std::unordered_set<char> group_answers;
  while (std::getline(input, line)) {
    if (line.empty()) {
      total_count += group_answers.size();
      group_answers.clear();
      continue;
    }
    for (char c : line) {
      group_answers.insert(c);
    }
  }
  total_count += group_answers.size();
  std::cout << "Total count: " << total_count << "\n";
  return 0;
}
