#include <fstream>
#include <iostream>
#include <sstream>

int main(int argc, char** argv) {
  std::string file = "input.txt";
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [input file]\n";
    return 1;
  } else if (argc == 2) {
    file = argv[1];
  }
  std::ifstream input(file);
  std::string row;
  ssize_t acc = 2026;
  while (std::getline(input, row)) {
    std::istringstream iss(row);
    std::string first, op;
    iss >> first >> first >> first >> op;
    ssize_t value;
    if (op == "+") {
      iss >> value;
    } else {
      value = std::stoll(first);
      iss >> first;
    }
    std::string cond;
    if (iss >> cond) {
      iss >> cond >> cond;
      ssize_t cond_value;
      iss >> cond_value;
      if ((cond == ">" && acc <= cond_value) ||
          (cond == "<" && acc >= cond_value)) {
        continue;
      }
    }
    if (op == "+") {
      acc += value;
    } else {
      acc = value - acc;
    }
  }

  std::cout << "Final accumulator: " << acc << "\n";
}
