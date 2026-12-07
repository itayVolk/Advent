#include <fstream>
#include <iostream>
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
  std::string line;
  std::vector<std::vector<size_t>> coords(1000, std::vector<size_t>(1000, 0));
  size_t count = 0;
  while (std::getline(input, line) && !line.empty()) {
    std::istringstream iss(line);
    size_t x1, y1, x2, y2;
    char comma, arrow1, arrow2;
    iss >> x1 >> comma >> y1 >> arrow1 >> arrow2 >> x2 >> comma >> y2;
    if (x1 == x2) {
      for (size_t y = std::min(y1, y2); y <= std::max(y1, y2); ++y) {
        ++coords[y][x1];
        if (coords[y][x1] == 2) {
          ++count;
        }
      }
    } else if (y1 == y2) {
      for (size_t x = std::min(x1, x2); x <= std::max(x1, x2); ++x) {
        ++coords[y1][x];
        if (coords[y1][x] == 2) {
          ++count;
        }
      }
    } else {
      ssize_t dx = (x2 > x1) ? 1 : -1;
      ssize_t dy = (y2 > y1) ? 1 : -1;
      size_t length =
          std::abs(static_cast<ssize_t>(x2) - static_cast<ssize_t>(x1));
      for (size_t i = 0; i <= length; ++i) {
        size_t x = x1 + i * dx;
        size_t y = y1 + i * dy;
        ++coords[y][x];
        if (coords[y][x] == 2) {
          ++count;
        }
      }
    }
  }
  std::cout << "Overlapping points: " << count << "\n";
}
