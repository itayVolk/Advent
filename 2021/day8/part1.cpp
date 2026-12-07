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
  size_t count = 0;
  while (input >> line) {
    if (line == "|") {
      for (size_t i = 0; i < 4; ++i) {
        input >> line;
        if (line.length() == 2 || line.length() == 3 || line.length() == 4 ||
            line.length() == 7) {
          ++count;
        }
      }
    }
  }
  std::cout << "Count: " << count << "\n";
}
