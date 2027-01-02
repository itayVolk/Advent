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
  size_t max_id = 0;
  while (std::getline(input, line)) {
    size_t id = 0;
    for (char c : line) {
      id <<= 1;
      if (c == 'B' || c == 'R') id |= 1;
    }
    if (id > max_id) max_id = id;
  }
  std::cout << "Max ID: " << max_id << "\n";
  return 0;
}
