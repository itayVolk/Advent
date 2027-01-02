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
  size_t count = 0, x = 0;
  while (std::getline(input, line)) {
    count += (line[x % line.size()] == '#');
    x += 3;
  }
  std::cout << "Trees encountered: " << count << "\n";
  return 0;
}
