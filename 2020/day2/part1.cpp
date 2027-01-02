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
    size_t min, max;
    char c, trash;
    std::string password;
    std::istringstream iss(line);
    iss >> min >> trash >> max >> c >> trash >> password;
    size_t count = 0;
    for (char ch : password) {
      count += (ch == c);
    }
    valid_count += (count >= min && count <= max);
  }
  std::cout << "Valid passwords: " << valid_count << "\n";
  return 0;
}
