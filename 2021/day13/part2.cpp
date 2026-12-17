#include <deque>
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
  std::vector<std::pair<size_t, size_t>> dots;
  size_t max_x = 0, max_y = 0;
  std::string line;
  while (std::getline(input, line) && !line.empty()) {
    std::istringstream iss(line);
    size_t x, y;
    char comma;
    iss >> x >> comma >> y;
    dots.emplace_back(x, y);
    if (x > max_x) max_x = x;
    if (y > max_y) max_y = y;
  }

  std::vector<std::pair<bool, size_t>> folds;
  while (std::getline(input, line)) {
    std::stringstream ss(line);
    ss >> line >> line;
    size_t fold_line;
    char axis, eq;
    ss >> axis >> eq >> fold_line;
    folds.emplace_back(axis == 'x', fold_line);
    if (axis == 'x' && fold_line < max_x) max_x = fold_line;
    if (axis == 'y' && fold_line < max_y) max_y = fold_line;
  }
  std::vector<std::vector<bool>> grid(max_y, std::vector<bool>(max_x, false));
  for (const auto& dot : dots) {
    size_t x = dot.first;
    size_t y = dot.second;
    for (const auto& [axis, fold_line] : folds) {
      if (axis && x > fold_line) {
        x = fold_line - (x - fold_line);
      } else if (!axis && y > fold_line) {
        y = fold_line - (y - fold_line);
      }
    }
    grid[y][x] = true;
  }
  for (const auto& row : grid) {
    for (bool cell : row) {
      std::cout << (cell ? "█" : " ");
    }
    std::cout << "\n";
  }
}
