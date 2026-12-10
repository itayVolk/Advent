#include <deque>
#include <fstream>
#include <iostream>
#include <vector>

struct Position {
  size_t y;
  size_t x;
  size_t steps;
};

int main(int argc, char** argv) {
  std::string file = "input.txt";
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [input file]\n";
    return 1;
  } else if (argc == 2) {
    file = argv[1];
  }
  std::ifstream input(file);
  std::string row;
  std::vector<std::string> grid;
  std::vector<std::pair<size_t, size_t>> robots;
  size_t cost = 1;
  while (input >> row) {
    size_t block = 0;
    for (size_t j = 0; j < row.length(); ++j) {
      if (row[j] == '.') {
        continue;
      }
      if (row[j] == '@') {
        robots.push_back({grid.size(), j});
      }
      if (row[j] == '#') {
        ++block;
      }
    }
    grid.push_back(row);
    if (grid.size() > 1 && block == row.length()) {
      size_t total = 0;
      for (const auto& [i, j] : robots) {
        std::deque<Position> stack = {{i, j, 0}};
        bool first = true;
        while (!stack.empty()) {
          auto [y, x, steps] = stack.front();
          stack.pop_front();
          if (grid[y][x] == 'S') {
            total += steps;
            break;
          }
          if (first) {
            first = false;
          } else if (grid[y][x] != '.') {
            continue;
          }
          grid[y][x] = '#';  // mark as visited
          ++steps;
          if (x > 0 && grid[y][x - 1] != '#')
            stack.push_back({y, x - 1, steps});
          if (x < grid[y].size() - 1 && grid[y][x + 1] != '#')
            stack.push_back({y, x + 1, steps});
          if (y > 0 && grid[y - 1][x] != '#')
            stack.push_back({y - 1, x, steps});
          if (y < grid.size() - 1 && grid[y + 1][x] != '#')
            stack.push_back({y + 1, x, steps});
        }
      }
      grid.clear();
      robots.clear();
      cost *= total;
    }
  }

  std::cout << "Cost: " << cost << "\n";
}
