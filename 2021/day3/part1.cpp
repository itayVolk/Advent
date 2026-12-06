#include <fstream>
#include <iostream>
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
  std::vector<size_t> counts;
  size_t total = 0;
  std::string cur;
  while (input >> cur) {
    for (size_t i = 0; i < cur.size(); ++i) {
      if (counts.size() <= i) {
        counts.push_back(0);
      }
      if (cur[i] == '1') {
        ++counts[i];
      }
    }
    ++total;
  }
  size_t gamma = 0, epsilon = 0;
  for (size_t i = 0; i < counts.size(); i++) {
    gamma <<= 1;
    epsilon <<= 1;
    if (counts[i] > total / 2) {
      gamma |= 1;
    } else {
      epsilon |= 1;
    }
  }
  std::cout << "Gamma: " << gamma << ", Epsilon: " << epsilon
            << "\nMult: " << gamma * epsilon << "\n";
}
