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
  size_t valid = 0, fields = 0;
  while (std::getline(input, line)) {
    if (line.empty()) {
      if (fields == 7) {
        ++valid;
      }
      fields = 0;
      continue;
    }
    std::istringstream iss(line);
    std::string kv;
    while (iss >> kv) {
      std::string key = kv.substr(0, 3);
      if (key == "cid") continue;
      ++fields;
    }
  }
  if (fields == 7) {
    ++valid;
  }
  std::cout << "Valid passports: " << valid << "\n";
  return 0;
}
