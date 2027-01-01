#include <array>
#include <fstream>
#include <iostream>
#include <queue>
#include <unordered_map>

enum Pose {
  HALL1,
  HALL2,
  HALL3,
  HALL4,
  HALL5,
  HALL6,
  HALL7,
  ROOMAU,
  ROOMAD,
  ROOMBU,
  ROOMBD,
  ROOMCU,
  ROOMCD,
  ROOMDU,
  ROOMDD,
  POSE_MAX
};

Pose operator++(Pose& p) {
  return p = static_cast<Pose>(static_cast<int>(p) + 1);
}

Pose operator+=(Pose& p, int i) {
  return p = static_cast<Pose>(static_cast<int>(p) + i);
}

Pose operator+(Pose p, int i) {
  return static_cast<Pose>(static_cast<int>(p) + i);
}

struct Move {
  size_t cost;
  std::array<char, POSE_MAX> state;

  bool operator<(const Move& other) const { return cost > other.cost; }
};

namespace std {
template <>
struct hash<array<char, POSE_MAX>> {
  size_t operator()(const array<char, POSE_MAX>& a) const {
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
  if (p == HALL1) {
    return 0;
  }
  if (p == HALL7) {
    return 10;
  }
  if (p >= HALL2 && p <= HALL6) {
    return (p - HALL2) * 2 + 1;
  }
  return (p - ROOMAU) / 2 * 2 + 2;
}

bool clear(Pose from, Pose to, const std::array<char, POSE_MAX>& state) {
  ssize_t start = std::min(pose_x(from), pose_x(to));
  ssize_t end = std::max(pose_x(from), pose_x(to));
  for (Pose p = HALL1; p <= HALL7; ++p) {
    if (p == from || pose_x(p) < start || pose_x(p) > end) continue;
    if (state[p]) return false;
  }
  return true;
}

void enqueue(std::priority_queue<Move>& pq,
             std::unordered_map<std::array<char, POSE_MAX>, size_t>& seen,
             const Move& move, Pose from, Pose to, bool lower) {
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
  std::array<char, POSE_MAX> state{};
  std::getline(input, line);
  state[ROOMAU] = line[3];
  state[ROOMBU] = line[5];
  state[ROOMCU] = line[7];
  state[ROOMDU] = line[9];
  std::getline(input, line);
  state[ROOMAD] = line[3];
  state[ROOMBD] = line[5];
  state[ROOMCD] = line[7];
  state[ROOMDD] = line[9];
  std::unordered_map<std::array<char, POSE_MAX>, size_t> seen;
  std::priority_queue<Move> pq;
  pq.push(Move{0, state});
  seen[state] = 0;
  state[ROOMAU] = 'A';
  state[ROOMAD] = 'A';
  state[ROOMBU] = 'B';
  state[ROOMBD] = 'B';
  state[ROOMCU] = 'C';
  state[ROOMCD] = 'C';
  state[ROOMDU] = 'D';
  state[ROOMDD] = 'D';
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
    for (Pose h = HALL1; h <= HALL7; ++h) {
      char amphipod = move.state[h];
      if (!amphipod) continue;
      Pose room = ROOMAU + (amphipod - 'A') * 2;
      // Upper must be free, and lower must not contain a different type.
      if (move.state[room]) continue;
      if (move.state[room + 1] && move.state[room + 1] != amphipod) {
        continue;
      }
      if (!clear(h, room, move.state)) continue;
      enqueue(pq, seen, move, h, room + (!move.state[room + 1]),
              !move.state[room + 1]);
      moved = true;
    }
    if (moved) continue;
    // Room -> hallway
    for (Pose room = ROOMAU; room <= ROOMDU; room += 2) {
      // Only the uppermost amphipod can leave.
      Pose source = room + !move.state[room];
      char amphipod = move.state[source];
      if (!amphipod) continue;
      if (amphipod - 'A' == (room - ROOMAU) / 2 &&
          (source == room + 1 || move.state[room + 1] == amphipod)) {
        continue;
      }
      for (Pose h = HALL1; h <= HALL7; ++h) {
        if (!clear(room, h, move.state)) continue;
        enqueue(pq, seen, move, source, h, source != room);
      }
    }
  }
  std::cout << "Final cost: " << seen[state] << "\n";
}
