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
  bool first_person = true;
  while (std::getline(input, line)) {
    if (line.empty()) {
      total_count += group_answers.size();
      group_answers.clear();
      first_person = true;
      continue;
    }
    if (first_person) {
      for (char c : line) {
        group_answers.insert(c);
      }
      first_person = false;
      continue;
    }
    std::unordered_set<char> current_answers;
    for (char c : line) {
      if (group_answers.count(c)) {
        current_answers.insert(c);
      }
    }
    group_answers = std::move(current_answers);
  }
  total_count += group_answers.size();
  std::cout << "Total count: " << total_count << "\n";
  return 0;
}
