#include <array>
#include <fstream>
#include <iostream>
#include <sstream>

constexpr std::array<size_t, 7> options = {1, 3, 6, 7, 6, 3, 1};

std::pair<size_t, size_t> play(size_t p1, size_t s1, size_t p2, size_t s2,
                               bool turn) {
  std::pair<size_t, size_t> result = {0, 0};
  for (size_t i = 3; i <= 9; ++i) {
    std::pair<size_t, size_t> sub_result;
    if (turn) {
      size_t new_p1 = (p1 + i) % 10;
      if (s1 + new_p1 + 1 >= 21) {
        result.first += options[i - 3];
        continue;
      }
      sub_result = play(new_p1, s1 + new_p1 + 1, p2, s2, !turn);
    } else {
      size_t new_p2 = (p2 + i) % 10;
      if (s2 + new_p2 + 1 >= 21) {
        result.second += options[i - 3];
        continue;
      }
      sub_result = play(p1, s1, new_p2, s2 + new_p2 + 1, !turn);
    }
    result.first += sub_result.first * options[i - 3];
    result.second += sub_result.second * options[i - 3];
  }
  return result;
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
  size_t p1, p2;
  std::getline(input, line);
  std::string trash;
  std::istringstream iss(line);
  iss >> trash >> trash >> trash >> trash >> p1;
  std::getline(input, line);
  iss.clear();
  iss.str(line);
  iss >> trash >> trash >> trash >> trash >> p2;
  auto result = play(p1 - 1, 0, p2 - 1, 0, true);
  std::cout << "Player 1 wins in " << result.first << " universes\n";
  std::cout << "Player 2 wins in " << result.second << " universes\n";
  std::cout << "Result: " << std::max(result.first, result.second) << "\n";
}
