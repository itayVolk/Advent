#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <vector>

struct Bag {
  std::vector<Bag*> contains;
};

bool contains_shiny_gold(const Bag& bag, const Bag& shiny_gold) {
  for (const auto& inner_bag : bag.contains) {
    if (inner_bag == &shiny_gold || contains_shiny_gold(*inner_bag, shiny_gold)) {
      return true;
    }
  }
  return false;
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
      iss >> temp;
      std::string color = temp;
      iss >> temp;
      bag.contains.push_back(&bags[color + " " + temp]);
      iss >> temp;
    } while (temp.back() == ',' && iss >> temp);
  }
  size_t count = 0;
  Bag& shiny_gold = bags["shiny gold"];
  for (const auto&[_, bag] : bags) {
    if (&bag == &shiny_gold) {
      continue;
    }
    if (contains_shiny_gold(bag, shiny_gold)) {
      count++;
    }
  }
  std::cout << "Total count: " << count << "\n";
  return 0;
}
