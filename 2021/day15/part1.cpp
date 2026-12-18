#include <fstream>
#include <iostream>
#include <limits>
#include <queue>
#include <vector>

struct Node {
  size_t x, y, cost;
  bool operator<(const Node& other) const { return cost > other.cost; }
};

constexpr size_t INF = std::numeric_limits<size_t>::max();

int main(int argc, char** argv) {
  std::string file = "input.txt";
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [input file]\n";
    return 1;
  } else if (argc == 2) {
    file = argv[1];
  }
  std::ifstream input(file);
  std::vector<std::string> grid;
  std::string line;
  while (std::getline(input, line) && !line.empty()) {
    grid.push_back(line);
  }

  std::vector<std::vector<size_t>> costs(
      grid.size(), std::vector<size_t>(grid[0].size(), INF));
  std::priority_queue<Node> pq;
  pq.push({0, 0, 0});
  auto& target_cost = costs[costs.size() - 1][costs[0].size() - 1];
  while (target_cost == INF) {
    Node node = pq.top();
    pq.pop();
    if (node.cost >= costs[node.y][node.x]) continue;
    costs[node.y][node.x] = node.cost;
    if (node.x > 0) {
      size_t new_cost = node.cost + grid[node.y][node.x - 1] - '0';
      if (new_cost < costs[node.y][node.x - 1])
        pq.push({node.x - 1, node.y, new_cost});
    }
    if (node.y > 0) {
      size_t new_cost = node.cost + grid[node.y - 1][node.x] - '0';
      if (new_cost < costs[node.y - 1][node.x])
        pq.push({node.x, node.y - 1, new_cost});
    }
    if (node.x + 1 < grid[0].size()) {
      size_t new_cost = node.cost + grid[node.y][node.x + 1] - '0';
      if (new_cost < costs[node.y][node.x + 1])
        pq.push({node.x + 1, node.y, new_cost});
    }
    if (node.y + 1 < grid.size()) {
      size_t new_cost = node.cost + grid[node.y + 1][node.x] - '0';
      if (new_cost < costs[node.y + 1][node.x])
        pq.push({node.x, node.y + 1, new_cost});
    }
  }
  std::cout << "Final cost: " << target_cost << "\n";
}
