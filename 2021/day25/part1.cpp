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
  std::vector<std::string> grid;
  while (std::getline(input, line)) {
    grid.push_back(line);
  }
  size_t step = 1;
  bool moved;
  do {
    moved = false;
    std::vector<std::string> new_grid = grid;
    // Move east-facing cucumbers
    for (size_t i = 0; i < grid.size(); ++i) {
      for (size_t j = 0; j < grid[i].size(); ++j) {
        if (grid[i][j] == '>' && grid[i][(j + 1) % grid[i].size()] == '.') {
          new_grid[i][j] = '.';
          new_grid[i][(j + 1) % grid[i].size()] = '>';
          moved = true;
        }
      }
    }
    grid = new_grid;
    // Move south-facing cucumbers
    for (size_t i = 0; i < grid.size(); ++i) {
      for (size_t j = 0; j < grid[i].size(); ++j) {
        if (grid[i][j] == 'v' && grid[(i + 1) % grid.size()][j] == '.') {
          new_grid[i][j] = '.';
          new_grid[(i + 1) % grid.size()][j] = 'v';
          moved = true;
        }
      }
    }
    grid = new_grid;
    ++step;
  } while (moved);
  std::cout << "Steps until no movement: " << step - 1 << "\n";
}
