#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
  std::string file = "input.txt";
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [input file]\n";
    return 1;
  } else if (argc == 2) {
    file = argv[1];
  }
  std::ifstream input(file);
  ssize_t x = 0, y = 0, count;
  std::string command;
  while (input >> command >> count) {
    if (command == "forward") {
      x += count;
    } else if (command == "down") {
      y += count;
    } else if (command == "up") {
      y -= count;
    }
  }
  std::cout << "Position: " << x << ", " << y << "\nMult: " << x * y << "\n";
}
