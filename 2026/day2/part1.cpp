#include <fstream>
#include <iostream>

size_t col_to_index(char c) {
  switch (c) {
    case 'r':
      return 0;
    case 'o':
      return 1;
    case 'y':
      return 2;
    case 'g':
      return 3;
    case 'b':
      return 4;
    case 'v':
      return 5;
  }
  throw std::out_of_range(std::string("Character '") + c +
                          "' is not \"roygbv\"");
}

int main(int argc, char** argv) {
  std::string file = "input.txt";
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [input file]\n";
    return 1;
  } else if (argc == 2) {
    file = argv[1];
  }
  std::ifstream input(file);
  std::string command;
  input >> command;

  size_t index = 0, distance = 0;
  for (auto& c : command) {
    size_t pos = col_to_index(c);
    if (pos > index) {
      distance += pos - index;
    } else {
      distance += 6 - index + pos;
    }
    index = pos;
  }
  std::cout << "Total distance: " << distance;
}