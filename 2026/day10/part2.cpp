#include <array>
#include <fstream>
#include <iostream>
#include <limits>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Position {
  std::vector<std::pair<size_t, size_t>> pos;
  size_t steps;

  bool operator==(const Position& other) const { return pos == other.pos; }
};

struct Entry {
  Position state;
  size_t score;

  bool operator<(const Entry& other) const {
    if (score != other.score) {
      return score > other.score;
    }
    return state.steps < other.state.steps;
  }
};

namespace std {
template <>
struct hash<Position> {
  std::size_t operator()(const Position& p) const noexcept {
    std::size_t seed = p.pos.size();
    for (const auto& [x, y] : p.pos) {
      seed ^= std::hash<size_t>{}(x) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
      seed ^= std::hash<size_t>{}(y) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    }
    return seed;
  }
};
}  // namespace std

constexpr std::array<std::pair<int, int>, 4> directions = {
    {{-1, 0}, {1, 0}, {0, -1}, {0, 1}}};
constexpr size_t MAX = std::numeric_limits<size_t>::max();

size_t heuristic(const Position& state,
                 const std::vector<std::vector<size_t>>& ids,
                 const std::vector<size_t>& single_distance,
                 const std::vector<size_t>& pair_distance,
                 const std::vector<std::pair<size_t, size_t>>& cells) {
  size_t result = 0;

  for (size_t i = 0; i < state.pos.size(); ++i) {
    auto [y, x] = state.pos[i];
    size_t a = ids[y][x];
    result = std::max(result, single_distance[a]);

    for (size_t j = 0; j < i; ++j) {
      auto [other_y, other_x] = state.pos[j];
      size_t b = ids[other_y][other_x];
      result = std::max(result, pair_distance[a * cells.size() + b]);
    }
  }

  return result;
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
  std::string row;
  std::vector<std::string> grid;
  std::vector<std::pair<size_t, size_t>> robots;
  size_t cost = 1;
  while (input >> row) {
    size_t block = 0;
    for (size_t j = 0; j < row.length(); ++j) {
      if (row[j] == '.') {
        continue;
      }
      if (row[j] == '@') {
        robots.push_back({grid.size(), j});
      }
      if (row[j] == '#') {
        ++block;
      }
    }
    grid.push_back(row);

    if (grid.size() > 1 && block == row.length()) {
      // Assign an ID to every walkable cell.
      std::vector<std::vector<size_t>> ids(
          grid.size(), std::vector<size_t>(grid[0].size(), MAX));
      std::vector<std::pair<size_t, size_t>> cells;
      std::vector<size_t> goals;
      for (size_t y = 0; y < grid.size(); ++y) {
        for (size_t x = 0; x < grid[y].size(); ++x) {
          if (grid[y][x] == '#') {
            continue;
          }
          size_t id = cells.size();
          ids[y][x] = id;
          cells.push_back({y, x});
          if (grid[y][x] == 'S') {
            goals.push_back(id);
          }
        }
      }
      // next[cell][direction] and its reverse edges.
      std::vector<std::array<size_t, 4>> next(cells.size());
      std::vector<std::array<std::vector<size_t>, 4>> reverse(cells.size());
      for (size_t id = 0; id < cells.size(); ++id) {
        auto [y, x] = cells[id];
        for (size_t d = 0; d < directions.size(); ++d) {
          auto [dy, dx] = directions[d];
          size_t ny = y + dy;
          size_t nx = x + dx;
          size_t destination = id;
          if (ny < grid.size() && nx < grid[ny].size() && grid[ny][nx] != '#') {
            destination = ids[ny][nx];
          }
          next[id][d] = destination;
          reverse[destination][d].push_back(id);
        }
      }
      // Distance from one robot to any goal.
      std::vector<size_t> single_distance(cells.size(), MAX);
      std::queue<size_t> single_queue;
      for (size_t goal : goals) {
        single_distance[goal] = 0;
        single_queue.push(goal);
      }
      while (!single_queue.empty()) {
        size_t cell = single_queue.front();
        single_queue.pop();
        for (size_t d = 0; d < directions.size(); ++d) {
          for (size_t previous : reverse[cell][d]) {
            if (single_distance[previous] == MAX) {
              single_distance[previous] = single_distance[cell] + 1;
              single_queue.push(previous);
            }
          }
        }
      }
      // Distance for two robots receiving the same directions.
      std::vector<size_t> pair_distance;
      if (robots.size() >= 2) {
        pair_distance.assign(cells.size() * cells.size(), MAX);
        std::queue<size_t> pair_queue;
        for (size_t a : goals) {
          for (size_t b : goals) {
            size_t pair = a * cells.size() + b;
            pair_distance[pair] = 0;
            pair_queue.push(pair);
          }
        }
        while (!pair_queue.empty()) {
          size_t pair = pair_queue.front();
          pair_queue.pop();
          size_t a = pair / cells.size();
          size_t b = pair % cells.size();
          for (size_t d = 0; d < directions.size(); ++d) {
            for (size_t previous_a : reverse[a][d]) {
              for (size_t previous_b : reverse[b][d]) {
                size_t previous = previous_a * cells.size() + previous_b;
                if (pair_distance[previous] == MAX) {
                  pair_distance[previous] = pair_distance[pair] + 1;
                  pair_queue.push(previous);
                }
              }
            }
          }
        }
      }
      // A* search for the optimal sequence of moves
      std::priority_queue<Entry, std::vector<Entry>> open;
      std::unordered_map<Position, size_t> best;
      Position start{robots, 0};
      size_t initial_h =
          heuristic(start, ids, single_distance, pair_distance, cells);
      best.emplace(start, 0);
      open.push({start, initial_h});
      while (!open.empty()) {
        Position current = open.top().state;
        open.pop();
        if (best.at(current) != current.steps) {
          continue;
        }
        if (!heuristic(current, ids, single_distance, pair_distance, cells)) {
          robots.clear();
          grid.clear();
          std::cout << "Reached goal with steps: " << current.steps << "\n";
          cost *= current.steps;
          break;
        }
        for (size_t d = 0; d < directions.size(); ++d) {
          Position candidate{current.pos, current.steps + 1};
          bool moved = false;
          for (auto& [y, x] : candidate.pos) {
            size_t from = ids[y][x];
            size_t to = next[from][d];
            moved |= from != to;
            std::tie(y, x) = cells[to];
          }
          if (!moved) {
            continue;
          }
          size_t candidate_h =
              heuristic(candidate, ids, single_distance, pair_distance, cells);
          if (candidate_h == MAX) {
            continue;
          }
          auto [it, inserted] = best.emplace(candidate, candidate.steps);
          if (!inserted && it->second <= candidate.steps) {
            continue;
          }
          it->second = candidate.steps;
          open.push({candidate, candidate.steps + candidate_h});
        }
      }
    }
  }

  std::cout << "Cost: " << cost << "\n";
}
