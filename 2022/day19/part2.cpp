#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <fstream>
#include <iostream>

static constexpr size_t FRAMES = 32;

size_t maximum(size_t cur, size_t rob, size_t left) {
  cur += rob * (left + 1);
  for (; left > 0; --left) {
    cur += left;
  }
  return cur;
}

void farm_res(std::array<size_t, 4>& robots, std::array<size_t, 4>& counts,
              ssize_t frames = 1) {
  for (size_t i = 0; i < robots.size(); ++i) {
    counts[i] += robots[i] * frames;
  }
}

void find_best(const std::array<size_t, 6>& costs,
               std::array<size_t, 4>& robots, std::array<size_t, 4> counts,
               size_t frame, size_t& optimal, size_t max_ore) {
  if (maximum(counts[3], robots[3], FRAMES - frame) <= optimal) {
    return;
  }
  auto pre_counts = counts;
  farm_res(robots, counts);
  if (frame == FRAMES) {
    if (optimal < counts[3]) {
      optimal = counts[3];
    }
    return;
  }
  ++frame;
  size_t base = counts[3] + robots[3] * (FRAMES + 1 - frame);
  if (base > optimal) {
    optimal = base;
  }
  if (robots[2] > 0) {
    ssize_t frames = std::max(
        std::max(std::ceil(((double)costs[5] - pre_counts[2]) / robots[2]),
                 std::ceil(((double)costs[4] - pre_counts[0]) / robots[0])),
        0.0);
    if (frames + frame <= FRAMES) {
      farm_res(robots, counts, frames);
      ++robots[3];
      counts[0] -= costs[4];
      counts[2] -= costs[5];
      find_best(costs, robots, counts, frame + frames, optimal, max_ore);
      --robots[3];
      farm_res(robots, counts, -frames);
      counts[0] += costs[4];
      counts[2] += costs[5];
    }
  }
  if (robots[1] > 0 && robots[2] < costs[5]) {
    ssize_t frames = std::max(
        std::max(std::ceil(((double)costs[3] - pre_counts[1]) / robots[1]),
                 std::ceil(((double)costs[2] - pre_counts[0]) / robots[0])),
        0.0);
    if (frames + frame < FRAMES) {
      farm_res(robots, counts, frames);
      ++robots[2];
      counts[0] -= costs[2];
      counts[1] -= costs[3];
      find_best(costs, robots, counts, frame + frames, optimal, max_ore);
      --robots[2];
      farm_res(robots, counts, -frames);
      counts[0] += costs[2];
      counts[1] += costs[3];
    }
  }
  if (robots[1] < costs[3]) {
    ssize_t frames = std::max(
        std::ceil(((double)costs[1] - pre_counts[0]) / robots[0]), 0.0);
    if (frames + frame < FRAMES) {
      farm_res(robots, counts, frames);
      ++robots[1];
      counts[0] -= costs[1];
      find_best(costs, robots, counts, frame + frames, optimal, max_ore);
      --robots[1];
      farm_res(robots, counts, -frames);
      counts[0] += costs[1];
    }
  }
  if (robots[0] < max_ore) {
    ssize_t frames = std::max(
        std::ceil(((double)costs[0] - pre_counts[0]) / robots[0]), 0.0);
    if (frames + frame < FRAMES) {
      farm_res(robots, counts, frames);
      ++robots[0];
      counts[0] -= costs[0];
      find_best(costs, robots, counts, frame + frames, optimal, max_ore);
      --robots[0];
      farm_res(robots, counts, -frames);
      counts[0] += costs[0];
    }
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
  size_t score = 1;
  std::string trash;
  size_t num;
  while (input >> trash >> num) {
    std::array<size_t, 6> costs;
    std::cout << "Run " << num << " costs={";
    for (auto& cost : costs) {
      while (input >> trash) {
        auto [ptr, ec] =
            std::from_chars(trash.data(), trash.data() + trash.size(), cost);
        if (ec == std::errc() && ptr == trash.data() + trash.size()) {
          break;
        }
      }
      std::cout << cost << ", ";
    }
    input >> trash;
    std::cout << "}\n";
    std::array<size_t, 4> robots = {1};
    size_t optimal = 0;
    size_t max_ore = std::max({costs[0], costs[1], costs[2], costs[4]});
    find_best(costs, robots, {}, 1, optimal, max_ore);
    score *= optimal;
    if (num >= 3) {
      break;
    }
  }
  std::cout << "Total quality: " << score;
}