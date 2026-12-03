#include <fstream>
#include <iostream>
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
  std::vector<std::vector<bool>> grid;
  std::string raw;
  while (input >> raw) {
    std::vector<bool> row;
    row.reserve(raw.length());
    for (const auto& c : raw) {
      row.push_back(c == '#');
    }
    grid.push_back(row);
  }

  size_t count = 0, h = grid.size(), w = grid[0].size();
  for (size_t y = 0; y < h - 1; ++y) {
    for (size_t x = 0; x < w - 1; ++x) {
      if (!grid[y][x]) {
        continue;
      }
      for (size_t dy = 0; dy < std::min(h - y, x + 1); ++dy) {
        for (size_t dx = 1; dx < std::min(w - x, h - y - dy); ++dx) {
          size_t ny = y + dy, nx = x - dy;
          count +=
              grid[ny][x + dx] && grid[y + dx][nx] && grid[ny + dx][nx + dx];
        }
      }
    }
  }
  std::cout << "Total count: " << count;
}
