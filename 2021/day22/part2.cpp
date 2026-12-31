#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <vector>

struct Cuboid {
  int x1, y1, z1;
  int x2, y2, z2;
  bool on;
  Cuboid(int x1_, int y1_, int z1_, int x2_, int y2_, int z2_, bool on_)
      : x1(x1_), y1(y1_), z1(z1_), x2(x2_), y2(y2_), z2(z2_), on(on_) {}

  std::optional<Cuboid> overlaps(const Cuboid& other) const {
    if (x1 > other.x2 || x2 < other.x1 || y1 > other.y2 || y2 < other.y1 ||
        z1 > other.z2 || z2 < other.z1)
      return std::nullopt;
    return Cuboid{std::max(x1, other.x1),
                  std::max(y1, other.y1),
                  std::max(z1, other.z1),
                  std::min(x2, other.x2),
                  std::min(y2, other.y2),
                  std::min(z2, other.z2),
                  !on};
  }

  ssize_t volume() const {
    return static_cast<ssize_t>(x2 - x1 + 1) *
           static_cast<ssize_t>(y2 - y1 + 1) *
           static_cast<ssize_t>(z2 - z1 + 1) * (on ? 1 : -1);
  }
};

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
  std::vector<Cuboid> cuboids;
  ssize_t count = 0;
  while (std::getline(input, line)) {
    std::string trash;
    std::istringstream iss(line);
    iss >> trash;
    bool on = (trash == "on");
    char c;
    int x1, x2, y1, y2, z1, z2;
    iss >> c >> c >> x1 >> c >> c >> x2 >> c >> c >> c >> y1 >> c >> c >> y2 >>
        c >> c >> c >> z1 >> c >> c >> z2;
    Cuboid current{x1, y1, z1, x2, y2, z2, on};
    std::vector<Cuboid> intersections;
    for (const auto& c : cuboids) {
      if (auto overlap = c.overlaps(current)) {
        count += overlap->volume();
        intersections.push_back(*overlap);
      }
    }
    cuboids.insert(cuboids.end(), intersections.begin(), intersections.end());
    if (on) {
      count += current.volume();
      cuboids.push_back(current);
    }
  }
  std::cout << "Total on cubes: " << count << "\n";
}
