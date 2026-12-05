#include <fstream>
#include <iostream>
#include <vector>

class ExpandableMap {
 public:
  ExpandableMap() = default;

  bool is_set(ssize_t x, ssize_t y) const {
    if (!in_map(x, y)) return false;
    return map[y - y_off][x - x_off].second;
  }

  size_t count(ssize_t x, ssize_t y) const {
    if (!in_map(x, y)) return 0;
    return map[y - y_off][x - x_off].first;
  }

  void increment(ssize_t x, ssize_t y) {
    if (!in_map(x, y)) expand(x, y);
    ++map[y - y_off][x - x_off].first;
  }

  void remove(ssize_t x, ssize_t y) {
    if (!in_map(x, y)) return;
    map[y - y_off][x - x_off].second = false;
  }

  void set(ssize_t x, ssize_t y) {
    if (!in_map(x, y)) expand(x, y);
    map[y - y_off][x - x_off].second = true;
    map[y - y_off][x - x_off].first = 0;
  }

  void reset_counts() {
    for (auto& row : map) {
      for (auto& cell : row) {
        cell.first = 0;
      }
    }
  }

 private:
  ssize_t width() const { return map.empty() ? 0 : map[0].size(); }

  ssize_t height() const { return map.size(); }

  bool in_map(ssize_t x, ssize_t y) const {
    return y - y_off >= 0 && y - y_off < height() && x - x_off >= 0 &&
           x - x_off < width();
  }

  void expand(ssize_t x, ssize_t y) {
    if (y < y_off) {
      size_t diff = y_off - y;
      map.insert(map.begin(), diff,
                 std::vector<std::pair<size_t, bool>>(width(), {0, false}));
      y_off = y;
    } else if (y >= y_off + height()) {
      size_t diff = y - (y_off + height()) + 1;
      map.insert(map.end(), diff,
                 std::vector<std::pair<size_t, bool>>(width(), {0, false}));
    }
    if (x < x_off) {
      size_t diff = x_off - x;
      for (auto& row : map) {
        row.insert(row.begin(), diff, {0, false});
      }
      x_off = x;
    } else if (x >= x_off + width()) {
      size_t diff = x - (x_off + width()) + 1;
      for (auto& row : map) {
        row.insert(row.end(), diff, {0, false});
      }
    }
  }

  ssize_t x_off = 0, y_off = 0;
  std::vector<std::vector<std::pair<size_t, bool>>> map;
};

bool check_dir(ExpandableMap& map, ssize_t x, ssize_t y, size_t dir) {
  switch (dir) {
    case 0:  // North
      return map.is_set(x, y - 1) || map.is_set(x - 1, y - 1) ||
             map.is_set(x + 1, y - 1);
    case 1:  // South
      return map.is_set(x, y + 1) || map.is_set(x - 1, y + 1) ||
             map.is_set(x + 1, y + 1);
    case 2:  // West
      return map.is_set(x - 1, y) || map.is_set(x - 1, y - 1) ||
             map.is_set(x - 1, y + 1);
    case 3:  // East
      return map.is_set(x + 1, y) || map.is_set(x + 1, y - 1) ||
             map.is_set(x + 1, y + 1);
    default:
      return false;
  }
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
  std::vector<std::tuple<ssize_t, ssize_t, size_t>> elves;
  size_t row_idx = 0;
  std::string line;
  while (input >> line) {
    for (size_t i = 0; i < line.size(); ++i) {
      if (line[i] == '#') {
        elves.push_back({i, row_idx, 0});
      }
    }
    ++row_idx;
  }
  ExpandableMap map;
  for (auto& [x, y, _] : elves) {
    map.set(x, y);
  }
  for (size_t round = 0; round < 10; ++round) {
    for (auto& [x, y, dir] : elves) {
      bool move = true;
      for (size_t dy = 0; dy < 3; ++dy) {
        for (size_t dx = 0; dx < 3; ++dx) {
          if (dx == 1 && dy == 1) continue;
          if (map.is_set(x + dx - 1, y + dy - 1)) {
            move = false;
            break;
          }
        }
        if (!move) break;
      }
      if (move) {
        dir = 4;
        continue;
      }
      dir = 0;
      while (dir != 4 && check_dir(map, x, y, (round + dir) % 4)) {
        ++dir;
      }
      if (dir == 4) {
        continue;  // No valid move found, skip to next elf
      }
      dir = (round + dir) % 4;
      switch (dir) {
        case 0:  // North
          map.increment(x, y - 1);
          break;
        case 1:  // South
          map.increment(x, y + 1);
          break;
        case 2:  // West
          map.increment(x - 1, y);
          break;
        case 3:  // East
          map.increment(x + 1, y);
          break;
      }
    }
    for (auto& [x, y, dir] : elves) {
      if (dir == 4) continue;
      ssize_t nx = x, ny = y;
      switch (dir) {
        case 0:  // North
          --ny;
          break;
        case 1:  // South
          ++ny;
          break;
        case 2:  // West
          --nx;
          break;
        case 3:  // East
          ++nx;
          break;
      }
      if (map.count(nx, ny) != 1) {
        continue;  // Skip move if many attempt
      }
      map.remove(x, y);
      x = nx;
      y = ny;
      map.set(x, y);
    }
    map.reset_counts();
  }
  ssize_t min_x = 0, max_x = 0, min_y = 0, max_y = 0;
  for (auto& [x, y, _] : elves) {
    min_x = std::min(min_x, x);
    max_x = std::max(max_x, x);
    min_y = std::min(min_y, y);
    max_y = std::max(max_y, y);
  }
  std::cout << "Empty ground tiles: "
            << (max_x - min_x + 1) * (max_y - min_y + 1) - elves.size() << "\n";
}
