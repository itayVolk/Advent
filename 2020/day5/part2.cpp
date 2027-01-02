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
  std::string line;
  std::vector<bool> seats(1024, false);
  while (std::getline(input, line)) {
    size_t id = 0;
    for (char c : line) {
      id <<= 1;
      if (c == 'B' || c == 'R') id |= 1;
    }
    seats[id] = true;
  }
  for (size_t i = 1; i < seats.size() - 1; ++i) {
    if (!seats[i] && seats[i - 1] && seats[i + 1]) {
      std::cout << "My seat ID: " << i << "\n";
      return 0;
    }
  }
  std::cerr << "No seat found\n";
  return 1;
}
