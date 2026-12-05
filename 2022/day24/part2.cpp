#include <fstream>
#include <iostream>
#include <numeric>
#include <queue>
#include <unordered_set>
#include <vector>

struct PoseData {
  size_t x, y;   // position
  size_t t;      // time step
  size_t stage;  // stage of the journey

  bool operator<(const PoseData& other) const {
    if (stage == other.stage) {
      return t > other.t;  // for priority_queue to act as min-heap based on time
    }
    return stage < other.stage;
  }

  bool operator==(const PoseData& other) const {
    return x == other.x && y == other.y && t == other.t && stage == other.stage;
  }
};

template <typename T>
inline void hash_combine(std::size_t& seed, const T& val) {
  seed ^= std::hash<T>{}(val) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
}

template <>
struct std::hash<PoseData> {
  std::size_t operator()(const PoseData& d) const noexcept {
    std::size_t h1 = std::hash<size_t>{}(d.x);
    std::size_t h2 = std::hash<size_t>{}(d.y);
    std::size_t h3 = std::hash<size_t>{}(d.t);
    std::size_t h4 = std::hash<size_t>{}(d.stage);

    // Combine hashes (boost::hash_combine pattern)
    std::size_t seed = 0;
    hash_combine(seed, h1);
    hash_combine(seed, h2);
    hash_combine(seed, h3);
    hash_combine(seed, h4);
    return seed;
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
  input >> line;
  size_t width = line.size() - 2, height = 1;
  std::vector<std::tuple<size_t, size_t, char>> blizzards;
  while (input >> line) {
    for (size_t i = 1; i < line.size() - 1; ++i) {
      char c = line[i];
      if (c == '^' || c == 'v' || c == '<' || c == '>') {
        blizzards.push_back({i - 1, height, c});
      }
    }
    ++height;
  }
  height -= 2;
  const size_t period = std::lcm(width, height);
  std::vector<std::vector<std::vector<bool>>> blizzard_map(
      period,
      std::vector<std::vector<bool>>(height, std::vector<bool>(width, false)));
  for (auto& [bx, by, bc] : blizzards) {
    for (size_t t = 0; t < period; ++t) {
      size_t nx = bx, ny = by;
      if (bc == '^') ny = (by - t % height - 1 + height) % height + 1;
      if (bc == 'v') ny = (by + t - 1) % height + 1;
      if (bc == '<') nx = (bx - t % width + width) % width;
      if (bc == '>') nx = (bx + t) % width;
      blizzard_map[t][ny - 1][nx] = true;
    }
  }
  std::cout << "Period: " << period << "\n";

  std::unordered_set<PoseData> achieved_pose;
  std::queue<PoseData> to_test;
  to_test.push({0, 0, 0, 0});
  achieved_pose.insert({0, 0, 0, 0});
  // Generate possible moves (up, down, left, right, stay)
  const std::vector<std::tuple<int, int>> moves = {
      {0, 1}, {1, 0}, {0, -1}, {-1, 0}, {0, 0}};
  while (!to_test.empty()) {
    auto current = to_test.front();
    if (current.y == height + 1 && current.x == width - 1) {
      if (current.stage == 2) {
        std::cout << "Reached final goal at time " << current.t << "\n";
        return 0;
      }
      if (current.stage == 0) {
        ++current.stage;  // Move to the next stage
      }
    }
    if (current.y == 0 && current.x == 0 && current.stage == 1) {
      current.stage = 2;  // Move to the next stage
    }
    to_test.pop();
    for (auto [dx, dy] : moves) {
      size_t nx = current.x + dx;
      size_t ny = current.y + dy;
      bool entrance = nx == 0 && ny == 0;
      bool exit = nx == width - 1 && ny == height + 1;
      bool interior = nx < width && ny >= 1 && ny <= height;
      if (!entrance && !exit && !interior) {
        continue;
      }
      size_t nt = current.t + 1;
      if (interior && blizzard_map[nt % period][ny - 1][nx]) {
        continue;
      }
      PoseData key{nx, ny, nt % period, current.stage};
      if (achieved_pose.insert(key).second) {
        to_test.push({nx, ny, nt, current.stage});
      }
    }
  }
  std::cout << "No path is possible\n";
}
