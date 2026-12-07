#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

int main(int argc, char** argv) {
  std::string file = "input.txt";
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [input file]\n";
    return 1;
  } else if (argc == 2) {
    file = argv[1];
  }
  std::ifstream input(file);
  std::vector<size_t> fish(9, 0);
  size_t age;
  std::string line;
  std::getline(input, line);
  std::istringstream iss(line);
  while (iss >> age) {
    ++fish[age];
    if (iss.peek() == ',') {
      iss.ignore();
    }
  }
  for (size_t i = 0; i < 256; ++i) {
    size_t new_fish = fish[0];
    for (size_t j = 0; j < 8; ++j) {
      fish[j] = fish[j + 1];
    }
    fish[6] += new_fish;
    fish[8] = new_fish;
  }
  size_t total = 0;
  for (auto f : fish) {
    total += f;
  }
  std::cout << "Total fish: " << total << "\n";
}
