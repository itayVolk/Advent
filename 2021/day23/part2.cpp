#include <array>
#include <fstream>
#include <iostream>
#include <queue>
#include <unordered_map>

struct Pose {
  bool hall;
  size_t col;
  size_t row;

  Pose operator++() {
    if (hall) {
      if (col < 6) {
        col++;
        return *this;
      }
      hall = false;
      col = 0;
      row = 0;
      return *this;
    }
    row++;
    return *this;
  }

  bool operator==(const Pose& other) const {
    return hall == other.hall && col == other.col && row == other.row;
  }

  bool operator!=(const Pose& other) const { return !(*this == other); }

  bool operator<=(const Pose& other) const {
    if (hall != other.hall) return hall > other.hall;
    if (col != other.col) return col < other.col;
    return row <= other.row;
  }

  operator size_t() const {
    if (hall) return col;
    return 7 + col * 4 + row;
  }

  Pose operator+(size_t i) const {
    if (hall) {
      Pose result = *this;
      result.col += i;
      return result;
    } else {
      Pose result = *this;
      result.row += i;
      return result;
    }
  }

  static constexpr Pose hbegin() { return Pose{true, 0, 0}; }
  static constexpr Pose hend() { return Pose{true, 6, 0}; }

  static constexpr size_t MAX = 23;  // 7 hallway positions + 16 room positions
};

struct Move {
  size_t cost;
  std::array<char, Pose::MAX> state;

  bool operator<(const Move& other) const { return cost > other.cost; }
};

namespace std {
template <>
struct hash<array<char, Pose::MAX>> {
  size_t operator()(const array<char, Pose::MAX>& a) const {
    size_t h = 0;
    for (char c : a) {
      h = h * 31 + hash<char>()(c);
    }
    return h;
  }
};
}  // namespace std

size_t energy(char amphipod) {
  size_t cost = 1;
  for (; amphipod > 'A'; amphipod--) {
    cost *= 10;
  }
  return cost;
}

ssize_t pose_x(Pose p) {
  if (!p.hall) {
    return p.col * 2 + 2;
  }
  if (p.col == 0) {
    return 0;
  }
  if (p.col == 6) {
    return 10;
  }
  return (p.col - 1) * 2 + 1;
}

bool clear(Pose from, Pose to, const std::array<char, Pose::MAX>& state) {
  ssize_t start = std::min(pose_x(from), pose_x(to));
  ssize_t end = std::max(pose_x(from), pose_x(to));
  for (Pose p = Pose::hbegin(); p <= Pose::hend(); ++p) {
    if (p == from || pose_x(p) < start || pose_x(p) > end) continue;
    if (state[p]) return false;
  }
  return true;
}

void enqueue(std::priority_queue<Move>& pq,
             std::unordered_map<std::array<char, Pose::MAX>, size_t>& seen,
             const Move& move, Pose from, Pose to, size_t lower) {
  auto next = move.state;
  char amphipod = next[from];
  next[to] = amphipod;
  next[from] = '\0';
  size_t cost = move.cost + (std::abs(pose_x(from) - pose_x(to)) + 1 + lower) *
                                energy(amphipod);
  auto it = seen.find(next);
  if (it == seen.end() || cost < it->second) {
    seen[next] = cost;
    pq.push(Move{cost, next});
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
  std::string line;
  for (size_t i = 0; i < 2; ++i) {
    std::getline(input, line);
  }
  std::array<char, Pose::MAX> state{};
  std::getline(input, line);
  for (size_t i = 0; i < 4; ++i) {
    state[Pose{false, i, 0}] = line[3 + i * 2];
  }
  state[Pose{false, 0, 1}] = 'D';
  state[Pose{false, 1, 1}] = 'C';
  state[Pose{false, 2, 1}] = 'B';
  state[Pose{false, 3, 1}] = 'A';
  state[Pose{false, 0, 2}] = 'D';
  state[Pose{false, 1, 2}] = 'B';
  state[Pose{false, 2, 2}] = 'A';
  state[Pose{false, 3, 2}] = 'C';
  std::getline(input, line);
  for (size_t i = 0; i < 4; ++i) {
    state[Pose{false, i, 3}] = line[3 + i * 2];
  }
  std::unordered_map<std::array<char, Pose::MAX>, size_t> seen;
  std::priority_queue<Move> pq;
  pq.push(Move{0, state});
  seen[state] = 0;
  for (size_t i = 0; i < 4; ++i) {
    for (size_t j = 0; j < 4; ++j) {
      state[Pose{false, j, i}] = 'A' + j;
    }
  }
  while (!pq.empty()) {
    Move move = pq.top();
    pq.pop();
    if (seen.find(move.state) != seen.end() && seen[move.state] < move.cost) {
      continue;
    }
    if (move.state == state) {
      std::cout << "Reached final state with score " << move.cost << "\n";
      return 0;
    }
    seen[move.state] = move.cost;
    // Hallway -> destination room
    bool moved = false;
    for (Pose h = Pose::hbegin(); h <= Pose::hend(); ++h) {
      char amphipod = move.state[h];
      if (!amphipod) continue;
      Pose room{false, static_cast<size_t>(amphipod - 'A'), 0};
      bool can_move = true;
      size_t target = 4;
      for (size_t i = 0; i < 4; ++i) {
        Pose lower = room + i;
        if (move.state[lower] && move.state[lower] != amphipod) {
          can_move = false;
          break;
        }
        if (!move.state[lower]) {
          target = i;
        }
      }
      if (!can_move || !clear(h, room, move.state)) continue;
      moved = true;
      enqueue(pq, seen, move, h, room + target, target);
    }
    if (moved) continue;
    // Room -> hallway
    for (Pose room{false, 0, 0}; room <= Pose{false, 3, 0}; ++room.col) {
      // Only the uppermost amphipod can leave.
      Pose source = room;
      while (source.row < 4 && !move.state[source]) ++source;
      if (source.row == 4) continue;
      char amphipod = move.state[source];
      if (!amphipod) continue;
      if (static_cast<size_t>(amphipod - 'A') == room.col) {
        bool done = true;
        for (size_t i = 0; i < 4; ++i) {
          Pose lower = room + i;
          if (move.state[lower] && move.state[lower] != amphipod) {
            done = false;
            break;
          }
        }
        if (done) continue;
      }
      for (Pose h = Pose::hbegin(); h <= Pose::hend(); ++h) {
        if (!clear(room, h, move.state)) continue;
        enqueue(pq, seen, move, source, h, source.row);
      }
    }
  }
  std::cout << "Final cost: " << seen[state] << "\n";
}
