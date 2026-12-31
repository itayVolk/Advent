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
  std::string line;
  std::vector<std::vector<std::vector<bool>>> cubes(
      101, std::vector<std::vector<bool>>(101, std::vector<bool>(101, false)));
  while (std::getline(input, line)) {
    std::string trash;
    std::istringstream iss(line);
    iss >> trash;
    bool on = (trash == "on");
    char c;
    int x1, x2, y1, y2, z1, z2;
    iss >> c >> c >> x1 >> c >> c >> x2 >> c >> c >> c >> y1 >> c >> c >> y2 >>
        c >> c >> c >> z1 >> c >> c >> z2;
    for (int x = std::max(x1, -50); x <= std::min(x2, 50); ++x) {
      for (int y = std::max(y1, -50); y <= std::min(y2, 50); ++y) {
        for (int z = std::max(z1, -50); z <= std::min(z2, 50); ++z) {
          cubes[x + 50][y + 50][z + 50] = on;
        }
      }
    }
  }
  size_t count = 0;
  for (int x = 0; x < 101; ++x) {
    for (int y = 0; y < 101; ++y) {
      for (int z = 0; z < 101; ++z) {
        if (cubes[x][y][z]) ++count;
      }
    }
  }
  std::cout << "Total on cubes: " << count << "\n";
}
