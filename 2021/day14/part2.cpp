#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>

int main(int argc, char** argv) {
  std::string file = "input.txt";
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [input file]\n";
    return 1;
  } else if (argc == 2) {
    file = argv[1];
  }
  std::ifstream input(file);
  std::string polymer_template;
  std::getline(input, polymer_template);
  std::string line;
  std::getline(input, line);  // skip the empty line
  std::unordered_map<std::string, char> insertion_rules;
  std::unordered_map<std::string, size_t> pair_counts;
  for (size_t i = 0; i < polymer_template.size() - 1; ++i) {
    std::string pair = polymer_template.substr(i, 2);
    ++pair_counts[pair];
  }
  while (std::getline(input, line) && !line.empty()) {
    std::istringstream iss(line);
    std::string pair;
    char arrow, insert;
    iss >> pair >> arrow >> arrow >> insert;
    insertion_rules[pair] = insert;
  }

  for (size_t step = 0; step < 40; ++step) {
    std::unordered_map<std::string, size_t> next;
    for (const auto& [pair, count] : pair_counts) {
      if (insertion_rules.find(pair) != insertion_rules.end()) {
        char insert = insertion_rules[pair];
        std::string left = {pair[0], insert};
        std::string right = {insert, pair[1]};
        next[left] += count;
        next[right] += count;
      } else {
        next[pair] += count;
      }
    }
    pair_counts = next;
  }
  std::unordered_map<char, size_t> element_counts;
  for (const auto& [pair, count] : pair_counts) {
    element_counts[pair[0]] += count;
    element_counts[pair[1]] += count;
  }
  size_t max_count = 0, min_count = SIZE_MAX;
  for (const auto& [element, count] : element_counts) {
    if (count > max_count) max_count = count;
    if (count < min_count) min_count = count;
  }
  std::cout << "Range: " << (max_count - min_count) / 2 << "\n";
}
