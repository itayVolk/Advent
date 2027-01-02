#include <array>
#include <fstream>
#include <iostream>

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
  std::array<size_t, 5> count = {0, 0, 0, 0, 0};
  std::array<size_t, 5> x = {0, 0, 0, 0, 0};
  size_t row = 0;
  while (std::getline(input, line)) {
    for (size_t i = 0; i < 4; ++i) {
      count[i] += (line[x[i] % line.size()] == '#');
    }
    if (row % 2 == 0) {
      count[4] += (line[x[4] % line.size()] == '#');
      x[4] += 1;
    }
    x[0] += 1;
    x[1] += 3;
    x[2] += 5;
    x[3] += 7;
    ++row;
  }
  size_t product = 1;
  for (size_t i = 0; i < 5; ++i) {
    product *= count[i];
  }
  std::cout << "Product of trees encountered: " << product << "\n";
  return 0;
}
