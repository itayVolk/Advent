#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>

struct Loc {
  ssize_t x, y;
  Loc* shift;
  Loc* next;
};

std::pair<ssize_t, ssize_t> find_pose(Loc* loc) {
  if (!loc->shift) {
    return {loc->x, loc->y};
  }
  if (!loc->next) {
    auto [sx, sy] = find_pose(loc->shift);
    loc->x += sx;
    loc->y += sy;
    loc->shift = nullptr;
    return {loc->x, loc->y};
  }
  auto [rx, ry] = find_pose(loc->shift);
  auto [lx, ly] = find_pose(loc->next);
  loc->x = (rx + lx) / 2;
  loc->y = (ry + ly) / 2;
  loc->shift = nullptr;
  loc->next = nullptr;
  return {loc->x, loc->y};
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
  std::unordered_map<std::string, Loc> locations;
  std::string line;
  while (std::getline(input, line)) {
    std::istringstream iss(line);
    std::string id;
    iss >> id;
    iss.ignore();
    Loc& loc = locations[id];
    iss >> id >> id;
    if (id == "at") {
      char c;
      iss >> loc.x >> c >> loc.y;
    } else if (id == "between") {
      iss >> id;
      loc.shift = &locations[id];
      iss >> id >> id;
      loc.next = &locations[id];
    } else {
      std::istringstream shift(id);
      char c;
      shift >> loc.x >> c >> loc.y;
      iss >> id >> id;
      loc.shift = &locations[id];
    }
  }

  auto [x, y] = find_pose(&locations["SHOVEL"]);
  std::cout << "Location of SHOVEL: " << x << "," << y << "\n";
}
