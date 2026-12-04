// > 62318
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

bool x_in_row(const std::vector<std::pair<size_t, std::vector<bool>>>& map,
              size_t y, size_t x) {
  return x >= map[y].first && x < map[y].first + map[y].second.size();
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
  std::vector<std::pair<size_t, std::vector<bool>>> map;
  std::string line;
  while (std::getline(input, line) && !line.empty()) {
    size_t col = 0;
    std::vector<bool> row_data;
    for (char c : line) {
      if (c == ' ') {
        ++col;
        continue;
      }
      row_data.push_back(c == '#');
    }
    map.push_back({col, row_data});
  }

  std::getline(input, line);  // Consume the instructions
  size_t y = 0, x = map[0].first, d = 0;
  std::istringstream instructions(line);
  char turn;
  size_t steps;
  while (instructions >> steps) {
    for (size_t i = 0; i < steps; ++i) {
      size_t ny = y, nx = x;
      if (d == 0) {
        ++nx;
        if (!x_in_row(map, y, nx)) {
          nx = map[y].first;  // Wrap around to the beginning of the row
        }
      } else if (d == 1) {
        ++ny;
        if (ny >= map.size() || !x_in_row(map, ny, x)) {
          ny = 0;
          while (!x_in_row(map, ny, x)) {
            // Wrap around to the first row that contains the current x
            ++ny;
            if (ny >= map.size()) {
              ny = 0;
            }
          }
        }
      } else if (d == 2) {
        --nx;
        if (!x_in_row(map, y, nx)) {
          nx = map[y].first + map[y].second.size() - 1;  // Wrap to end of row
        }
      } else if (d == 3) {
        --ny;
        if (ny >= map.size() || !x_in_row(map, ny, x)) {
          ny = map.size() - 1;
          while (!x_in_row(map, ny, x)) {
            if (ny == 0) {
              ny = map.size() - 1;
            } else {
              --ny;
            }
          }
        }
      }
      if (map[ny].second[nx - map[ny].first]) {
        break;
      }
      y = ny;
      x = nx;
    }
    if (instructions >> turn) {
      if (turn == 'R') {
        d = (d + 1) % 4;
      } else if (turn == 'L') {
        d = (d + 3) % 4;
      }
    }
  }
  std::cout << "Final position: (" << y << ", " << x << "), dir: " << d
            << "\nAnswer: " << (1000 * (y + 1) + 4 * (x + 1) + d);
}
