#include <fstream>
#include <iostream>
#include <sstream>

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
  size_t valid_count = 0;
  while (std::getline(input, line)) {
    size_t i1, i2;
    char c, trash;
    std::string password;
    std::istringstream iss(line);
    iss >> i1 >> trash >> i2 >> c >> trash >> password;
    valid_count += ((password[i1 - 1] == c) != (password[i2 - 1] == c));
  }
  std::cout << "Valid passwords: " << valid_count << "\n";
  return 0;
}
