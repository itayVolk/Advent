#include <array>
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

  std::array<size_t, 6> counts;
  for (size_t i = 0; i < counts.size(); ++i) {
    counts[i] = 0;
  }
  for (auto& c : command) {
    ++counts[col_to_index(c)];
  }
  size_t distance = 0;
  for (size_t i = 0; i < counts.size(); ++i) {
    if (counts[i] != 0) {
      distance += (counts[i] - 1) * 6;
    }
  }
  size_t index = 0;
  do {
    size_t pos = index;
    do {
      if (pos == 0) {
        pos = 6;
      }
      --pos;
    } while (pos != index && counts[pos] == 0);
    if (pos == 0) {
      break;
    }
    distance += 6 - index + pos;
    index = pos;
  } while (index != 0);
  std::cout << "Total distance: " << distance;
}