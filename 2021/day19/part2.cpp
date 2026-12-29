#include <array>
#include <fstream>
#include <iostream>
#include <list>
#include <map>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Beacon {
  ssize_t x, y, z;

  constexpr bool operator==(const Beacon& other) const {
    return x == other.x && y == other.y && z == other.z;
  }

  ssize_t operator[](ssize_t index) const {
    ssize_t sign = (index < 0 ? -1 : 1);
    size_t loc = static_cast<size_t>(std::abs(index)) - 1;
    switch (loc) {
      case 0:
        return sign * x;
      case 1:
        return sign * y;
      case 2:
        return sign * z;
      default:
        throw std::out_of_range("Index out of range");
    }
  }

  constexpr Beacon operator+(const Beacon& other) const {
    return {x + other.x, y + other.y, z + other.z};
  }
  constexpr Beacon operator-(const Beacon& other) const {
    return {x - other.x, y - other.y, z - other.z};
  }
};

struct Pair {
  Beacon a, b;

  constexpr bool operator==(const Pair& other) const {
    return (a == other.a && b == other.b) || (a == other.b && b == other.a);
  }

  constexpr size_t dist() const {
    ssize_t dx = a.x - b.x;
    ssize_t dy = a.y - b.y;
    ssize_t dz = a.z - b.z;
    return static_cast<size_t>(dx * dx + dy * dy + dz * dz);
  }
};

namespace std {
template <>
struct hash<Beacon> {
  std::size_t operator()(const Beacon& b) const {
    return ((std::hash<ssize_t>()(b.x) ^ (std::hash<ssize_t>()(b.y) << 1)) >>
            1) ^
           (std::hash<ssize_t>()(b.z) << 1);
  }
};
template <>
struct hash<Pair> {
  std::size_t operator()(const Pair& p) const {
    return ((std::hash<Beacon>()(p.a) ^ (std::hash<Beacon>()(p.b) << 1)) >> 1);
  }
};
}  // namespace std

constexpr std::array<std::tuple<ssize_t, ssize_t, ssize_t>, 24> rotations = {
    {// positive x
     {1, 2, 3},
     {1, -3, 2},
     {1, -2, -3},
     {1, 3, -2},
     // negative x
     {-1, -2, 3},
     {-1, 3, 2},
     {-1, 2, -3},
     {-1, -3, -2},
     // positive y
     {2, 3, 1},
     {2, -1, 3},
     {2, -3, -1},
     {2, 1, -3},
     // negative y
     {-2, -3, 1},
     {-2, 1, 3},
     {-2, 3, -1},
     {-2, -1, -3},
     // positive z
     {3, 1, 2},
     {3, -2, 1},
     {3, -1, -2},
     {3, 2, -1},
     // negative z
     {-3, -1, 2},
     {-3, 2, 1},
     {-3, 1, -2},
     {-3, -2, -1}}};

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
  std::unordered_set<Beacon> beacons;
  std::multimap<size_t, Pair> beacon_map;
  std::list<std::array<std::vector<Beacon>, 24>> scanners;
  std::vector<Beacon> scanner_positions;
  size_t max_dist = 0;
  while (std::getline(input, line)) {
    std::vector<Beacon> scanner_beacons;
    while (std::getline(input, line) && !line.empty()) {
      std::istringstream iss(line);
      Beacon b;
      char comma;
      iss >> b.x >> comma >> b.y >> comma >> b.z;
      scanner_beacons.push_back(b);
    }
    if (scanner_beacons.empty()) {
      continue;
    }
    // If this is the first scanner, add all its beacons to the set.
    if (beacons.empty()) {
      beacons.insert(scanner_beacons.begin(), scanner_beacons.end());
      for (size_t i = 0; i < scanner_beacons.size(); ++i) {
        for (size_t j = i + 1; j < scanner_beacons.size(); ++j) {
          Pair p{scanner_beacons[i], scanner_beacons[j]};
          beacon_map.emplace(p.dist(), p);
        }
      }
      continue;
    }
    // Precompute every rotation
    std::array<std::vector<Beacon>, 24> rotated_scanners;
    for (size_t i = 0; i < 24; ++i) {
      for (const auto& b : scanner_beacons) {
        Beacon rotated;
        rotated.x = b[std::get<0>(rotations[i])];
        rotated.y = b[std::get<1>(rotations[i])];
        rotated.z = b[std::get<2>(rotations[i])];
        rotated_scanners[i].push_back(rotated);
      }
    }
    scanners.push_front(rotated_scanners);

    // Go over all scanners and try to match beacons with the existing set.
    bool found_match = false;
    for (auto it = scanners.begin(); found_match || it != scanners.end();) {
      if (it == scanners.end()) {
        if (scanners.empty()) {
          break;
        }
        it = scanners.begin();
        found_match = false;
      }
      const auto& scanner = *it;
      const auto& original = scanner[0];
      // Vote for each beacon's potential match based on pairwise distances.
      std::vector<std::unordered_map<Beacon, size_t>> votes(original.size());
      for (size_t i = 0; i < original.size() - 1; ++i) {
        for (size_t j = i + 1; j < original.size(); ++j) {
          Pair p{original[i], original[j]};
          auto [first, last] = beacon_map.equal_range(p.dist());
          for (auto pair_it = first; pair_it != last; ++pair_it) {
            const Pair& known = pair_it->second;
            ++votes[i][known.a];
            ++votes[j][known.b];
            ++votes[i][known.b];
            ++votes[j][known.a];
          }
        }
      }
      // Check if any beacon has enough votes to consider it as a match.
      bool match = false;
      for (size_t i = 0; i < original.size() && !match; ++i) {
        for (const auto& [root, count] : votes[i]) {
          if (count < 11) {
            continue;
          }
          for (const auto& rot : scanner) {
            Beacon candidate = root - rot[i];
            size_t overlaps = 0;
            for (const auto& b : rot) {
              overlaps += beacons.count(candidate + b);
              if (overlaps >= 12) {
                match = true;
                break;
              }
            }
            if (match) {
              for (const auto& pos : scanner_positions) {
                size_t dist = std::abs(candidate.x - pos.x) + std::abs(candidate.y - pos.y) + std::abs(candidate.z - pos.z);
                if (dist > max_dist) {
                  max_dist = dist;
                }
              }
              scanner_positions.push_back(candidate);
              for (const auto& b : rot) {
                Beacon translated = candidate + b;
                if (beacons.count(translated)) continue;
                for (const auto& existing : beacons) {
                  Pair p{translated, existing};
                  beacon_map.emplace(p.dist(), p);
                }
                beacons.insert(translated);
              }
              break;
            }
          }
          if (match) break;
        }
      }
      if (match) {
        it = scanners.erase(it);
        found_match = true;
      } else {
        ++it;
      }
    }
  }

  std::cout << "Maximum Manhattan distance between scanners: " << max_dist << "\n";
}
