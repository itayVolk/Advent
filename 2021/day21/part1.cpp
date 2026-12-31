#include <fstream>
#include <iostream>
#include <sstream>

size_t roll(size_t& rolls, size_t& pos) {
  size_t result = 0;
  for (size_t i = 0; i < 3; ++i) {
    result += (++rolls) % 100;
  }
  pos = (pos + result) % 10;
  return pos + 1;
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
  size_t s1, s2;
  std::getline(input, line);
  std::string trash;
  std::istringstream iss(line);
  iss >> trash >> trash >> trash >> trash >> p1;
  --p1;
  std::getline(input, line);
  iss.clear();
  iss.str(line);
  iss >> trash >> trash >> trash >> trash >> p2;
  --p2;
  s1 = 0;
  s2 = 0;
  size_t rolls = 0;
  while (s1 < 1000 && s2 < 1000) {
    s1 += roll(rolls, p1);
    if (s1 >= 1000) break;
    s2 += roll(rolls, p2);
  }
  std::cout << "Player 1: " << p1 + 1 << " Score: " << s1 << "\n";
  std::cout << "Player 2: " << p2 + 1 << " Score: " << s2 << "\n";
  std::cout << "Total rolls: " << rolls << "\n";
  std::cout << "Result: " << std::min(s1, s2) * rolls << "\n";
}
