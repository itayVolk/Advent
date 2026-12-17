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
  std::getline(input, line); // skip the empty line after the polymer template
  std::unordered_map<std::string, char> insertion_rules;
  while (std::getline(input, line) && !line.empty()) {
    std::istringstream iss(line);
    std::string pair;
    char arrow, insert;
    iss >> pair >> arrow >> arrow >> insert;
    insertion_rules[pair] = insert;
  }

  for (size_t step = 0; step < 10; ++step) {
    std::string next_polymer;
    for (size_t i = 0; i < polymer_template.size() - 1; ++i) {
      std::string pair = polymer_template.substr(i, 2);
      next_polymer += polymer_template[i];
      if (insertion_rules.find(pair) != insertion_rules.end()) {
        next_polymer += insertion_rules[pair];
      }
    }
    next_polymer += polymer_template.back();
    polymer_template = next_polymer;
  }
  std::unordered_map<char, size_t> element_counts;
  for (char c : polymer_template) {
    ++element_counts[c];
  }
  size_t max_count = 0, min_count = SIZE_MAX;
  for (const auto& [element, count] : element_counts) {
    if (count > max_count) max_count = count;
    if (count < min_count) min_count = count;
  }
  std::cout << "Range: " << (max_count - min_count) << "\n";
}
