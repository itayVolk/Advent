#include <fstream>
#include <iostream>
#include <list>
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
  std::list<ssize_t> numbers;
  std::vector<std::list<ssize_t>::iterator> iterators;
  std::list<ssize_t>::iterator zero_it;
  ssize_t num;
  while (input >> num) {
    numbers.push_back(num * 811589153);
    iterators.push_back(std::prev(numbers.end()));
    if (num == 0) {
      zero_it = std::prev(numbers.end());
    }
  }

  for (size_t round = 0; round < 10; ++round) {
    for (auto it : iterators) {
      ssize_t val = *it % static_cast<ssize_t>(numbers.size() - 1);
      if (val == 0) {
        continue;
      }
      auto target = it;
      if (val > 0) {
        for (ssize_t i = 0; i <= val; ++i) {
          target = std::next(target);
          if (target == numbers.end()) {
            target = numbers.begin();
          }
        }
      } else {
        for (ssize_t i = 0; i < -val; ++i) {
          if (target == numbers.begin()) {
            target = numbers.end();
          }
          target = std::prev(target);
        }
      }
      numbers.splice(target, numbers, it);
    }
  }
  ssize_t result = 0;
  for (int i = 0; i < 3; ++i) {
    for (ssize_t j = 0; j < 1000 % static_cast<ssize_t>(numbers.size()); ++j) {
      zero_it = std::next(zero_it);
      if (zero_it == numbers.end()) {
        zero_it = numbers.begin();
      }
    }
    result += *zero_it;
  }
  std::cout << result << "\n";
}