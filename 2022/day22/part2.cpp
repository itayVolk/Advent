// < 138400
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
  size_t face_size = map[0].first;
  size_t y = 0, x = map[0].first, d = 0;
  std::istringstream instructions(line);
  char turn;
  size_t steps;
  while (instructions >> steps) {
    for (size_t i = 0; i < steps; ++i) {
      size_t ny = y, nx = x, nd = d;
      if (d == 0) {
        ++nx;
        if (!x_in_row(map, y, nx)) {
          if (y < face_size) {  // 2 -> 4
            ny = face_size * 3 - 1 - y;
            nx = face_size * 2 - 1;
            nd = 2;                        // Facing left
          } else if (y < face_size * 2) {  // 3 -> 2
            ny = face_size - 1;
            nx = y + face_size;
            nd = 3;                        // Facing up
          } else if (y < face_size * 3) {  // 4 -> 2
            ny = face_size * 3 - 1 - y;
            nx = face_size * 3 - 1;
            nd = 2;  // Facing left
          } else {   // 6 -> 4
            ny = face_size * 3 - 1;
            nx = y - face_size * 2;
            nd = 3;  // Facing up
          }
        }
      } else if (d == 1) {
        ++ny;
        if (ny >= map.size() || !x_in_row(map, ny, x)) {
          if (x < face_size) {  // 6 -> 2
            ny = 0;
            nx += face_size * 2;
          } else if (x < face_size * 2) {  // 4 -> 6
            ny = x + face_size * 2;
            nx = face_size - 1;
            nd = 2;  // Facing left
          } else {   // 2 -> 3
            ny = x - face_size;
            nx = face_size * 2 - 1;
            nd = 2;  // Facing left
          }
        }
      } else if (d == 2) {
        --nx;
        if (!x_in_row(map, y, nx)) {
          if (y < face_size) {  // 1 -> 5
            ny = face_size * 3 - 1 - y;
            nx = 0;
            nd = 0;                        // Facing right
          } else if (y < face_size * 2) {  // 3 -> 5
            ny = face_size * 2;
            nx = y - face_size;
            nd = 1;                        // Facing down
          } else if (y < face_size * 3) {  // 5 -> 1
            ny = face_size * 3 - 1 - y;
            nx = face_size;
            nd = 0;  // Facing right
          } else {   // 6 -> 1
            ny = 0;
            nx = y - face_size * 2;
            nd = 1;  // Facing down
          }
        }
      } else if (d == 3) {
        --ny;
        if (ny >= map.size() || !x_in_row(map, ny, x)) {
          if (x < face_size) {  // 5 -> 3
            ny = x + face_size;
            nx = face_size;
            nd = 0;                        // Facing right
          } else if (x < face_size * 2) {  // 1 -> 6
            ny = face_size * 2 + x;
            nx = 0;
            nd = 0;  // Facing right
          } else {   // 2 -> 6
            ny = face_size * 4 - 1;
            nx = x - face_size * 2;
            nd = 3;  // Facing up
          }
        }
      }
      if (map[ny].second[nx - map[ny].first]) {
        break;
      }
      y = ny;
      x = nx;
      d = nd;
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
