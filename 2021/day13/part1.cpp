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

  input >> line >> line >> line;
  size_t fold_line;
  char axis, eq;
  std::istringstream iss(line);
  iss >> axis >> eq >> fold_line;
  size_t dots_count = 0;
  std::vector<std::vector<bool>> grid(max_y + 1, std::vector<bool>(max_x + 1, false));
  for (const auto& dot : dots) {
    if (axis == 'x' && dot.first > fold_line) {
      if (grid[dot.second][fold_line - (dot.first - fold_line)]) continue;
      grid[dot.second][fold_line - (dot.first - fold_line)] = true;
      ++dots_count;
    } else if (axis == 'y' && dot.second > fold_line) {
      if (grid[fold_line - (dot.second - fold_line)][dot.first]) continue;
      grid[fold_line - (dot.second - fold_line)][dot.first] = true;
      ++dots_count;
    } else {
      if (grid[dot.second][dot.first]) continue;
      grid[dot.second][dot.first] = true;
      ++dots_count;
    }
  }
  std::cout << "Dots count: " << dots_count << "\n";
}
