#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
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
  size_t pos, max = 0;
  std::string line;
  std::getline(input, line);
  std::istringstream iss(line);
  std::vector<size_t> positions;
  while (iss >> pos) {
    positions.push_back(pos);
    if (pos > max) {
      max = pos;
    }
    if (iss.peek() == ',') {
      iss.ignore();
    }
  }
  size_t score = std::numeric_limits<size_t>::max();
  for (size_t i = 0; i <= max; ++i) {
    size_t s = 0;
    for (auto p : positions) {
      size_t d = (p > i) ? (p - i) : (i - p);
      s += d * (d + 1) / 2;
    }
    if (s < score) {
      score = s;
    }
  }
  std::cout << "Fuel consumption: " << score << "\n";
}
