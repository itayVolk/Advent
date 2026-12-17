#include <deque>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Cave {
  Cave(std::string name) : small(islower(name[0])) {}
  Cave() = default;

  bool small;
  bool visited = false;
  std::vector<Cave*> neighbors;
};

size_t countPaths(Cave* current, Cave* start, Cave* end, bool dupe) {
  if (current == end) return 1;

  size_t total = 0;
  for (Cave* next : current->neighbors) {
    if (next == start) continue;
    if (!next->small) {
      total += countPaths(next, start, end, dupe);
    } else if (!next->visited) {
      next->visited = true;
      total += countPaths(next, start, end, dupe);
      next->visited = false;
    } else if (!dupe) {
      total += countPaths(next, start, end, true);
    }
  }
  return total;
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
  std::unordered_map<std::string, Cave> caves;
  std::string line;
  while (input >> line) {
    auto dash = line.find('-');
    std::string from = line.substr(0, dash);
    std::string to = line.substr(dash + 1);
    if (caves.find(from) == caves.end()) {
      caves[from] = Cave(from);
    }
    if (caves.find(to) == caves.end()) {
      caves[to] = Cave(to);
    }
    caves[from].neighbors.push_back(&caves[to]);
    caves[to].neighbors.push_back(&caves[from]);
  }
  Cave* start = &caves["start"];
  size_t complete_paths = countPaths(start, start, &caves["end"], false);
  std::cout << "Complete paths: " << complete_paths << "\n";
}
