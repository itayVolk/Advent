#include <algorithm>
#include <fstream>
#include <iostream>
#include <ranges>

size_t triangular(size_t n) { return n * (n + 1) / 2; }

int main(int argc, char** argv) {
  std::string file = "input.txt";
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [input file]\n";
    return 1;
  } else if (argc == 2) {
    file = argv[1];
  }
  std::ifstream input(file);
  std::string trash, seed;
  input >> trash >> seed;
  size_t start, length;
  input >> trash >> trash >> start >> trash >> trash >> length;
  start += 100000000000000ULL - 1;

  // Get an upper bound on the number of steps needed
  size_t steps = 1;
  while (triangular(steps) < start + length) {
    steps *= 2;
  }
  auto view =
      std::views::iota(0ULL, steps + 1) | std::views::transform(triangular);

  std::cout << "Password: ";
  for (size_t i = start; i < start + length; ++i) {
    size_t idx = i;
    while (idx >= seed.length()) {
      // Find the largest step s.t. triangular(step) <= out - seed.length() + 1
      size_t step = std::ranges::lower_bound(view, idx - seed.length() + 1) -
                    view.begin() - 1;
      // Get the corresponding index in the previous step
      idx = seed.length() + triangular(step) + 2 * step - idx;
    }
    std::cout << seed[idx];
  }
  std::cout << "\n";
}
