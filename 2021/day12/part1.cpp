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
  std::vector<Cave*> neighbors;
};

struct Path {
  std::unordered_set<Cave*> visited;
  Cave* last;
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
  Cave* end = &caves["end"];
  std::deque<Path> paths;
  paths.push_back({{start}, start});
  size_t complete_paths = 0;
  while (!paths.empty()) {
    Path path = paths.front();
    paths.pop_front();
    if (path.last == end) {
      ++complete_paths;
      continue;
    }
    for (Cave* neighbor : path.last->neighbors) {
      if (neighbor->small && path.visited.count(neighbor)) {
        continue;
      }
      Path new_path = path;
      new_path.last = neighbor;
      if (neighbor->small) {
        new_path.visited.insert(neighbor);
      }
      paths.push_back(new_path);
    }
  }
  std::cout << "Complete paths: " << complete_paths << "\n";
}
