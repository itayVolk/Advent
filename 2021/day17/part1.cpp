#include <fstream>
#include <iostream>
#include <sstream>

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
  std::getline(input, line);
  std::string garbage;
  size_t x_min, x_max;
  ssize_t y_min, y_max;
  char c;
  std::istringstream iss(line);
  iss >> garbage >> garbage >> c >> c >> x_min >> c >> c >> x_max >> c >> c >>
      c >> y_min >> c >> c >> y_max;
  ssize_t max_height = 0;
  for (size_t initial_vy = 0; initial_vy <= static_cast<size_t>(-y_min - 1);
       ++initial_vy) {
    for (size_t initial_vx = 0; initial_vx <= x_max; ++initial_vx) {
      size_t x = 0, vx = initial_vx;
      ssize_t y = 0, vy = initial_vy, height = 0;
      while (y >= y_min) {
        x += vx;
        y += vy;
        if (y > height) height = y;
        if (vx > 0) --vx;
        --vy;
        if (x >= x_min && x <= x_max && y >= y_min && y <= y_max) {
          if (height > max_height) max_height = height;
          break;
        }
      }
    }
  }
  std::cout << "Max height: " << max_height << "\n";
}
