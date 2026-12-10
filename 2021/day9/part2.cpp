#include <algorithm>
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
  std::string line;
  std::vector<std::vector<size_t>> heights;
  while (input >> line) {
    std::vector<size_t> row;
    for (char c : line) {
      row.push_back(c - '0');
    }
    heights.push_back(row);
  }

  std::vector<size_t> basin_sizes;
  for (size_t i = 0; i < heights.size(); ++i) {
    for (size_t j = 0; j < heights[i].size(); ++j) {
      size_t current = heights[i][j];
      bool low_point = true;
      if (i > 0 && heights[i - 1][j] <= current) low_point = false;
      if (i < heights.size() - 1 && heights[i + 1][j] <= current)
        low_point = false;
      if (j > 0 && heights[i][j - 1] <= current) low_point = false;
      if (j < heights[i].size() - 1 && heights[i][j + 1] <= current)
        low_point = false;
      if (low_point && current != 9) {
        // Start a new basin from this low point
        size_t basin_size = 0;
        std::vector<std::pair<size_t, size_t>> stack = {{i, j}};
        while (!stack.empty()) {
          auto [x, y] = stack.back();
          stack.pop_back();
          if (heights[x][y] == 9) continue;
          ++basin_size;
          heights[x][y] = 9;  // mark as visited
          if (x > 0 && heights[x - 1][y] != 9) stack.push_back({x - 1, y});
          if (x < heights.size() - 1 && heights[x + 1][y] != 9)
            stack.push_back({x + 1, y});
          if (y > 0 && heights[x][y - 1] != 9) stack.push_back({x, y - 1});
          if (y < heights[x].size() - 1 && heights[x][y + 1] != 9)
            stack.push_back({x, y + 1});
        }
        basin_sizes.push_back(basin_size);
      }
    }
  }
  std::sort(basin_sizes.begin(), basin_sizes.end(), std::greater<size_t>());
  size_t product = 1;
  for (size_t i = 0; i < 3 && i < basin_sizes.size(); ++i) {
    product *= basin_sizes[i];
  }
  std::cout << "Product of the three largest basins: " << product << "\n";
}
