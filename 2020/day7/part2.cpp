#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <vector>

struct Bag {
  std::vector<std::pair<size_t, Bag*>> contains;
};

size_t contained(const Bag& bag) {
  size_t total = 0;
  for (const auto& [count, inner_bag] : bag.contains) {
    total += count * (1 + contained(*inner_bag));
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
  std::string line;
  std::unordered_map<std::string, Bag> bags;
  while (std::getline(input, line)) {
    std::string temp;
    std::istringstream iss(line);
    iss >> temp;
    std::string bag_color = temp;
    iss >> temp;
    Bag& bag = bags[bag_color + " " + temp];
    iss >> temp >> temp >> temp;
    if (temp == "no") {
      continue;
    }
    do {
      size_t count = std::stoul(temp);
      iss >> temp;
      std::string color = temp;
      iss >> temp;
      bag.contains.emplace_back(count, &bags[color + " " + temp]);
      iss >> temp;
    } while (temp.back() == ',' && iss >> temp);
  }
  std::cout << "Total count: " << contained(bags["shiny gold"]) << "\n";
  return 0;
}
