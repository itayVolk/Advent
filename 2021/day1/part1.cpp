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
  size_t count = 0, prev, curr;
  input >> prev;
  while (input >> curr) {
    if (curr > prev) {
      count++;
    }
    prev = curr;
  }
  std::cout << "Count: " << count << "\n";
}
