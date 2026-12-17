#include <deque>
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
  std::vector<std::string> grid;
  std::string line;
  while (input >> line) {
    grid.push_back(line);
  }
  size_t step = 0, count = 0;
  while (count != grid.size() * grid[0].size()) {
    count = 0;
    std::deque<std::pair<size_t, size_t>> to_flash;
    for (size_t i = 0; i < grid.size(); ++i) {
      for (size_t j = 0; j < grid[i].size(); ++j) {
        ++grid[i][j];
        if (grid[i][j] > '9') {
          to_flash.push_back({i, j});
        }
      }
    }
    while (!to_flash.empty()) {
      auto [i, j] = to_flash.front();
      to_flash.pop_front();
      for (int di = -1; di <= 1; ++di) {
        for (int dj = -1; dj <= 1; ++dj) {
          size_t ni = i + di, nj = j + dj;
          if (ni < grid.size() && nj < grid[ni].size()) {
            if (grid[ni][nj] == '9') {
              to_flash.push_back({ni, nj});
            }
            ++grid[ni][nj];
          }
        }
      }
    }
    for (size_t i = 0; i < grid.size(); ++i) {
      for (size_t j = 0; j < grid[i].size(); ++j) {
        if (grid[i][j] > '9') {
          grid[i][j] = '0';
          ++count;
        }
      }
    }
    ++step;
  }
  std::cout << "First step all flash: " << step << "\n";
}
