#include <fstream>
#include <iostream>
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
  std::vector<size_t> numbers;
  size_t number;
  while (input >> number) {
    for (size_t i = 0; i < numbers.size(); ++i) {
      for (size_t j = i + 1; j < numbers.size(); ++j) {
        if (numbers[i] + numbers[j] + number == 2020) {
          std::cout << "Score: " << numbers[i] * numbers[j] * number << "\n";
          return 0;
        }
      }
    }
    numbers.push_back(number);
  }
  std::cout << "No triplet found that sums to 2020\n";
  return 1;
}
