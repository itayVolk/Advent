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
  std::string trash, seed;
  input >> trash >> seed;
  size_t start, length;
  input >> trash >> trash >> start >> trash >> trash >> length;

  size_t step = 1;
  while (seed.length() < start + length) {
    for (size_t i = 1; i <= step; ++i) {
      seed += seed[step * 2 - i - 1];
    }
    ++step;
  }

  std::cout << "Password: " << seed.substr(start - 1, length) << "\n";
}
