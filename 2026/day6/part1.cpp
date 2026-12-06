#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <unordered_map>
#include <vector>

struct Light {
  size_t id;
  size_t edge_dist;
  std::vector<Light*> neighbors;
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
  std::unordered_map<size_t, Light> lights;
  std::string line;
  while (std::getline(input, line)) {
    std::istringstream iss(line);
    size_t id;
    iss >> id;
    iss.ignore();
    Light& light = lights[id];
    light.id = id;
    light.edge_dist = std::numeric_limits<size_t>::max();
    while (iss >> id) {
      iss.ignore();
      auto it = lights.find(id);
      if (it == lights.end()) {
        lights[id] = Light{id, std::numeric_limits<size_t>::max(), {}};
      }
      light.neighbors.push_back(&lights[id]);
      lights[id].neighbors.push_back(&light);
    }
  }

  for (auto& [_, light] : lights) {
    if (light.neighbors.size() < 4) {
      light.edge_dist = 0;
    }
  }

  size_t max_dist = std::sqrt(lights.size()) / 2 - 1;
  for (size_t i = 0; i < max_dist; ++i) {
    for (auto& [_, light] : lights) {
      if (light.edge_dist == std::numeric_limits<size_t>::max()) {
        bool next = false;
        for (auto neighbor : light.neighbors) {
          if (neighbor->edge_dist == i) {
            next = true;
            break;
          }
        }
        if (next) {
          light.edge_dist = i + 1;
        }
      }
    }
  }

  for (const auto& [id, light] : lights) {
    if (light.edge_dist == std::numeric_limits<size_t>::max()) {
      std::cout << "Light " << id << " is in the middle\n";
      return 0;
    }
  }
}
