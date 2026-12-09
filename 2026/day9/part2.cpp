#include <array>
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

std::optional<char> blocks_char(bool top, bool bottom, bool left, bool right) {
  if (top + bottom + left + right == 2) {
    if (top && bottom) return '-';
    if (left && right) return '|';
    if (top && left) return 'F';
    if (top && right) return '7';
    if (bottom && left) return 'L';
    if (bottom && right) return 'J';
  }
  return std::nullopt;
}

std::optional<char> connection_char(bool top, bool bottom, bool left,
                                    bool right) {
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
  auto c = blocks_char(top, bottom, left, right);
  if (c.has_value()) {
    return c;
  }

  // Check if we have a connection on two sides
  bool has_top = i > 0 && (grid[i - 1][j] == '|' || grid[i - 1][j] == '7' ||
                           grid[i - 1][j] == 'F');
  bool has_bottom =
      i < grid.size() - 1 &&
      (grid[i + 1][j] == '|' || grid[i + 1][j] == 'J' || grid[i + 1][j] == 'L');
  bool has_left = j > 0 && (grid[i][j - 1] == '-' || grid[i][j - 1] == 'F' ||
                            grid[i][j - 1] == 'L');
  bool has_right =
      j < grid[i].size() - 1 &&
      (grid[i][j + 1] == '-' || grid[i][j + 1] == '7' || grid[i][j + 1] == 'J');
  c = connection_char(has_top, has_bottom, has_left, has_right);
  if (c.has_value()) {
    return c;
  }

  // Trace a valid connection and see if it lands near this
  if ((top || bottom || left || right) &&
      (has_top || has_bottom || has_left || has_right)) {
    size_t x = j, y = i, px = j, py = i;
    // Find the first move
    if (has_top) {
      --y;
    } else if (has_bottom) {
      ++y;
    } else if (has_left) {
      --x;
    } else if (has_right) {
      ++x;
    }

    while (grid[y][x] != '.') {
      size_t nx = x, ny = y;
      if (grid[y][x] == '|') {
        ny += py == y - 1 ? 1 : -1;
      } else if (grid[y][x] == '-') {
        nx += px == x - 1 ? 1 : -1;
      } else if (grid[y][x] == 'F') {
        ny += px == x + 1;
        nx += py == y + 1;
      } else if (grid[y][x] == '7') {
        ny += px == x - 1;
        nx -= py == y + 1;
      } else if (grid[y][x] == 'L') {
        ny -= px == x + 1;
        nx += py == y - 1;
      } else if (grid[y][x] == 'J') {
        ny -= px == x - 1;
        nx -= py == y - 1;
      }
      px = x;
      py = y;
      x = nx;
      y = ny;
    }

    if (x == j - 1 && y == i) {
      return blocks_char(top, bottom, true, right);
    } else if (x == j + 1 && y == i) {
      return blocks_char(top, bottom, left, true);
    } else if (x == j && y == i - 1) {
      return blocks_char(true, bottom, left, right);
    } else if (x == j && y == i + 1) {
      return blocks_char(top, true, left, right);
    }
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

  std::array<std::pair<ssize_t, ssize_t>, 4> neighbors = {
      std::make_pair(-1, 0), std::make_pair(1, 0), std::make_pair(0, -1),
      std::make_pair(0, 1)};
  while (updated.size() > 0) {
    auto [i, j] = updated.front();
    updated.pop_front();
    // Check if the four neighboring cells can be determined
    for (auto [di, dj] : neighbors) {
      size_t ni = i + di;
      size_t nj = j + dj;
      if (ni < grid.size() && nj < grid[0].size() && grid[ni][nj] == '.') {
        auto val = determine_cell(grid, ni, nj);
        if (val.has_value()) {
          grid[ni][nj] = val.value();
          cost += pos_factor(ni, nj, grid[ni][nj]);
          updated.push_back({ni, nj});
        }
      }
    }

    // See if there are any non-local cells that can now be determined
    if (updated.empty()) {
      for (size_t i = 0; i < grid.size(); ++i) {
        for (size_t j = 0; j < grid[0].size(); ++j) {
          if (grid[i][j] == '.') {
            // A distant cell could have made this cell create a cycle
            auto val = determine_cell(grid, i, j);
            if (val.has_value()) {
              grid[i][j] = val.value();
              cost += pos_factor(i, j, grid[i][j]);
              updated.push_back({i, j});
            }
          }
        }
      }
    }
  }

  std::cout << "Cost: " << cost << "\n";
}
