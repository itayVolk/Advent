#include <deque>
#include <fstream>
#include <iostream>
#include <optional>
#include <vector>

size_t pos_factor(size_t i, size_t j, char c) {
  size_t factor = 1 + j * 1000 + i;
  if (c == '|') return 2 * factor;
  if (c == '-') return 3 * factor;
  if (c == 'F') return 5 * factor;
  if (c == '7') return 7 * factor;
  if (c == 'L') return 11 * factor;
  if (c == 'J') return 13 * factor;
  return factor;
}

std::optional<char> determine_cell(const std::vector<std::string>& grid,
                                   size_t i, size_t j) {
  // Check if we're blocked on two sides
  bool top = i == 0 || grid[i - 1][j] == '#' || grid[i - 1][j] == 'L' ||
             grid[i - 1][j] == 'J' || grid[i - 1][j] == '-';
  bool bottom = i == grid.size() - 1 || grid[i + 1][j] == '#' ||
                grid[i + 1][j] == 'F' || grid[i + 1][j] == '7' ||
                grid[i + 1][j] == '-';
  bool left = j == 0 || grid[i][j - 1] == '#' || grid[i][j - 1] == '|' ||
              grid[i][j - 1] == 'J' || grid[i][j - 1] == '7';
  bool right = j == grid[i].size() - 1 || grid[i][j + 1] == '#' ||
               grid[i][j + 1] == '|' || grid[i][j + 1] == 'L' ||
               grid[i][j + 1] == 'F';
  if (top + bottom + left + right == 2) {
    if (top && bottom) return '-';
    if (left && right) return '|';
    if (top && left) return 'F';
    if (top && right) return '7';
    if (bottom && left) return 'L';
    if (bottom && right) return 'J';
  }

  // Check if we have a connection on two sides
  top = i > 0 && (grid[i - 1][j] == '|' || grid[i - 1][j] == '7' ||
                  grid[i - 1][j] == 'F');
  bottom =
      i < grid.size() - 1 &&
      (grid[i + 1][j] == '|' || grid[i + 1][j] == 'J' || grid[i + 1][j] == 'L');
  left = j > 0 && (grid[i][j - 1] == '-' || grid[i][j - 1] == 'F' ||
                   grid[i][j - 1] == 'L');
  right =
      j < grid[i].size() - 1 &&
      (grid[i][j + 1] == '-' || grid[i][j + 1] == '7' || grid[i][j + 1] == 'J');
  if (top + bottom + left + right == 2) {
    if (top && bottom) return '|';
    if (left && right) return '-';
    if (top && left) return 'J';
    if (top && right) return 'L';
    if (bottom && left) return '7';
    if (bottom && right) return 'F';
  }
  return std::nullopt;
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
  std::string row;
  std::vector<std::string> grid;
  std::deque<std::pair<size_t, size_t>> updated;
  size_t cost = 0;
  while (input >> row) {
    for (size_t j = 0; j < row.length(); ++j) {
      if (row[j] == '.') {
        continue;
      }
      if (row[j] != '#') {
        cost += pos_factor(grid.size(), j, row[j]);
      }
      updated.push_back({grid.size(), j});
    }
    grid.push_back(row);
  }

  // Fill in corners if they are empty
  updated.push_front({0, 0});
  updated.push_front({0, grid[0].size() - 1});
  updated.push_front({grid.size() - 1, 0});
  updated.push_front({grid.size() - 1, grid[0].size() - 1});
  for (size_t idx = 0; idx < 4; ++idx) {
    auto [i, j] = updated.front();
    updated.pop_front();
    if (grid[i][j] == '.') {
      grid[i][j] = determine_cell(grid, i, j).value();
      cost += pos_factor(i, j, grid[i][j]);
      updated.push_back({i, j});
    }
  }

  while (updated.size() > 0) {
    auto [i, j] = updated.front();
    updated.pop_front();
    // Check if the four neighboring cells can be determined
    if (i > 0 && grid[i - 1][j] == '.') {
      auto val = determine_cell(grid, i - 1, j);
      if (val.has_value()) {
        grid[i - 1][j] = val.value();
        cost += pos_factor(i - 1, j, grid[i - 1][j]);
        updated.push_back({i - 1, j});
      }
    }
    if (i < grid.size() - 1 && grid[i + 1][j] == '.') {
      auto val = determine_cell(grid, i + 1, j);
      if (val.has_value()) {
        grid[i + 1][j] = val.value();
        cost += pos_factor(i + 1, j, grid[i + 1][j]);
        updated.push_back({i + 1, j});
      }
    }
    if (j > 0 && grid[i][j - 1] == '.') {
      auto val = determine_cell(grid, i, j - 1);
      if (val.has_value()) {
        grid[i][j - 1] = val.value();
        cost += pos_factor(i, j - 1, grid[i][j - 1]);
        updated.push_back({i, j - 1});
      }
    }
    if (j < grid[0].size() - 1 && grid[i][j + 1] == '.') {
      auto val = determine_cell(grid, i, j + 1);
      if (val.has_value()) {
        grid[i][j + 1] = val.value();
        cost += pos_factor(i, j + 1, grid[i][j + 1]);
        updated.push_back({i, j + 1});
      }
    }
  }

  std::cout << "Cost: " << cost << "\n";
}
