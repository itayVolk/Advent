
#include <array>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <unordered_map>
#include <vector>

struct Light {
  size_t id;
  size_t x;
  size_t y;
  std::vector<Light*> neighbors;
};

constexpr size_t MAX = std::numeric_limits<size_t>::max();

Light* next_clear(Light* current) {
  for (auto neighbor : current->neighbors) {
    if (neighbor->x == MAX) {
      return neighbor;
    }
  }
  return nullptr;
}

std::pair<ssize_t, ssize_t> rotate(ssize_t x, ssize_t y, size_t times) {
  for (size_t i = 0; i < times; ++i) {
    ssize_t temp = x;
    x = -y;
    y = temp;
  }
  return {x, y};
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
  std::unordered_map<size_t, Light> lights;
  std::string line;
  while (std::getline(input, line)) {
    std::istringstream iss(line);
    size_t id;
    iss >> id;
    iss.ignore();
    Light& light = lights[id];
    light.id = id;
    light.x = MAX;
    light.y = MAX;
    while (iss >> id) {
      iss.ignore();
      auto it = lights.find(id);
      if (it == lights.end()) {
        lights[id] = Light{id, MAX, MAX, {}};
      }
      light.neighbors.push_back(&lights[id]);
      lights[id].neighbors.push_back(&light);
    }
  }

  Light* start = nullptr;
  for (auto& [_, light] : lights) {  // Find a corner
    if (light.neighbors.size() == 2) {
      start = &light;
      break;
    }
  }

  start->x = 0;
  start->y = 0;
  Light* current = start;
  do {  // Walk along the top row until next corner is found
    for (auto neighbor : current->neighbors) {
      if (neighbor->x == MAX && neighbor->neighbors.size() < 4) {
        neighbor->x = current->x + 1;
        neighbor->y = 0;
        current = neighbor;
        break;
      }
    }
  } while (current->neighbors.size() == 3);

  current = start;
  size_t row = 1;
  std::array<size_t, 4> x_pose = {MAX, MAX, MAX, MAX};
  std::array<size_t, 4> y_pose = {MAX, MAX, MAX, MAX};
  current = next_clear(start);
  current->x = 0;
  current->y = row;
  Light* row_start = current;
  while (!(x_pose[0] != MAX && x_pose[1] != MAX && x_pose[2] != MAX &&
           x_pose[3] != MAX)) {
    Light* next = nullptr;
    for (auto neighbor : current->neighbors) {
      if (neighbor->x == MAX) {
        size_t num_neighbors = 0;
        for (auto n : neighbor->neighbors) {
          if (n->x != MAX) {
            ++num_neighbors;
          }
        }
        if (num_neighbors == 2) {
          neighbor->x = current->x + 1;
          neighbor->y = row;
          if (neighbor->id <= 3) {
            x_pose[neighbor->id - 1] = neighbor->x;
            y_pose[neighbor->id - 1] = neighbor->y;
          } else if (neighbor->id == 2026) {
            x_pose[3] = neighbor->x;
            y_pose[3] = neighbor->y;
          }
          next = neighbor;
          break;
        }
      }
    }
    if (next) {
      current = next;
    } else {
      row_start = next_clear(row_start);
      current = row_start;
      current->y = row;
      current->x = 0;
      ++row;
    }
  }

  std::cout << "Light 2026 at: (" << x_pose[3] << ", " << y_pose[3] << ")\n";
  for (size_t i = 0; i < 3; ++i) {
    std::cout << "Light " << i + 1 << " at: (" << x_pose[i] << ", " << y_pose[i]
              << ")\n";
  }

  for (size_t turn = 0; turn < 4; ++turn) {
    auto [rx, ry] = rotate(x_pose[0], y_pose[0], turn);
    ssize_t sx = 47 - rx, sy = 30 - ry;  // Find shift to reach target position

    std::tie(rx, ry) = rotate(x_pose[1], y_pose[1], turn);
    if (rx + sx != 29 || ry + sy != 59) {  // Check #2 is target after shift
      continue;
    }

    std::tie(rx, ry) = rotate(x_pose[2], y_pose[2], turn);
    if (rx + sx != 56 || ry + sy != 35) {  // Check #3 is target after shift
      continue;
    }

    std::tie(rx, ry) = rotate(x_pose[3], y_pose[3], turn);
    std::cout << "Light 2026 goes to: (" << rx + sx << ", " << ry + sy << ")\n";
    break;
  }
}
