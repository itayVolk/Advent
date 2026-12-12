#include <array>
#include <fstream>
#include <iostream>
#include <limits>
#include <queue>
#include <span>
#include <unordered_map>
#include <vector>

struct Coord {
  size_t x;
  size_t y;

  bool operator==(const Coord& other) const {
    return x == other.x && y == other.y;
  }
};

struct CostCoord {
  size_t cost;
  Coord coord;

  bool operator<(const CostCoord& other) const { return cost > other.cost; }
};

struct DirCoord {
  CostCoord coord;
  size_t dir;

  bool operator<(const DirCoord& other) const { return coord < other.coord; }
};

struct CoordPair {
  Coord c1;
  Coord c2;

  bool operator==(const CoordPair& other) const {
    return (c1 == other.c1 && c2 == other.c2) ||
           (c1 == other.c2 && c2 == other.c1);
  }
};
constexpr std::array<std::pair<ssize_t, ssize_t>, 4> DIR = {
    {{-1, 0}, {0, -1}, {0, 1}, {1, 0}}};
constexpr size_t MAX = std::numeric_limits<size_t>::max();

struct Room {
  std::vector<std::string> recursive;
  std::vector<std::string> mundane;
  std::vector<std::array<std::array<size_t, DIR.size()>, DIR.size()>>
      connections;
  std::vector<bool> computed;
};

void map_room(Room& room, size_t level, std::unordered_map<char, Room>& rooms) {
  if (!room.computed[level]) {
    room.computed[level] = true;
  } else {
    return;
  }
  auto& connections = room.connections[level];
  size_t size = room.mundane.size();
  size_t mid = size / 2;
  std::vector<Coord> points;
  points.push_back({0, mid});
  points.push_back({mid, 0});
  points.push_back({mid, size - 1});
  points.push_back({size - 1, mid});
  for (size_t i = 0; i < DIR.size(); ++i) {
    for (size_t j = 0; j < DIR.size(); ++j) {
      connections[i][j] = MAX;
    }
    connections[i][i] = 0;
  }
  if (level == 0) {
    auto& mundane = room.mundane;
    for (size_t i = 0; i < points.size() - 1; ++i) {
      std::vector<std::vector<size_t>> costs(size,
                                             std::vector<size_t>(size, MAX));
      std::deque<CostCoord> pq;
      pq.push_back(CostCoord{0, points[i]});
      while (!pq.empty()) {
        CostCoord current = pq.front();
        pq.pop_front();
        size_t cost = current.cost + 1;
        for (const auto& [dx, dy] : DIR) {
          size_t nx = current.coord.x + dx;
          size_t ny = current.coord.y + dy;
          if (nx < mundane[0].size() && ny < mundane.size() &&
              mundane[ny][nx] != '#' && cost < costs[ny][nx]) {
            costs[ny][nx] = cost;
            pq.push_back(CostCoord{cost, Coord{nx, ny}});
          }
        }
      }
      for (size_t j = i + 1; j < points.size(); ++j) {
        size_t cost = costs[points[j].y][points[j].x];
        connections[i][j] = cost;
        connections[j][i] = cost;
      }
    }
    return;
  }

  const auto& recursive = room.recursive;
  for (size_t i = 0; i < points.size() - 1; ++i) {
    std::vector<std::vector<std::array<size_t, DIR.size()>>> costs(
        size, std::vector<std::array<size_t, DIR.size()>>(
                  size, {MAX, MAX, MAX, MAX}));
    std::priority_queue<DirCoord> pq;
    costs[points[i].y][points[i].x][i] = 0;
    pq.push({{0, points[i]}, i});
    while (!pq.empty()) {
      auto current = pq.top();
      pq.pop();
      const auto coord = current.coord.coord;
      size_t cost = current.coord.cost;
      if (cost > costs[coord.y][coord.x][current.dir]) {
        continue;
      }
      auto& sub_room = rooms.at(recursive[coord.y][coord.x]);
      map_room(sub_room, level - 1, rooms);
      // Travel between sides within the current sub-room.
      for (size_t dir = 0; dir < DIR.size(); ++dir) {
        size_t distance = sub_room.connections[level - 1][current.dir][dir];
        if (distance == MAX) {
          continue;
        }
        size_t next_cost = cost + distance;
        if (next_cost < costs[coord.y][coord.x][dir]) {
          costs[coord.y][coord.x][dir] = next_cost;
          pq.push({{next_cost, coord}, dir});
        }
      }
      // Cross into the neighboring sub-room.
      auto [dx, dy] = DIR[current.dir];
      size_t nx = coord.x + dx;
      size_t ny = coord.y + dy;
      if (nx < size && ny < size) {
        size_t opposite = DIR.size() - 1 - current.dir;
        size_t next_cost = cost + 1;
        if (next_cost < costs[ny][nx][opposite]) {
          costs[ny][nx][opposite] = next_cost;
          pq.push({{next_cost, {nx, ny}}, opposite});
        }
      }
    }
    for (size_t j = i + 1; j < points.size(); ++j) {
      size_t cost = costs[points[j].y][points[j].x][j];
      connections[i][j] = cost;
      connections[j][i] = cost;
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
  std::string row;
  std::unordered_map<char, Room> grids;
  Room* current_room = nullptr;
  bool in_recursive = true;
  while (std::getline(input, row)) {
    if (current_room == nullptr) {
      current_room = &grids[row[6]];
      current_room->connections.resize(10);
      current_room->computed.resize(10);
      std::getline(input, row);
      continue;
    }
    if (in_recursive) {
      if (row == "") {
        in_recursive = false;
        continue;
      }
      current_room->recursive.push_back(row);
    } else {
      if (row == "") {
        std::getline(input, row);
        current_room = nullptr;
        in_recursive = true;
        continue;
      }
      current_room->mundane.push_back(row);
    }
  }

  auto& room = grids['T'];
  map_room(room, 9, grids);
  std::cout << "Dist: " << room.connections[9][0][DIR.size() - 1] << "\n";
}
