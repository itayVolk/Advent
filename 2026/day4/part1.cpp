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
  std::string code;
  size_t total = 0;
  while (input >> code) {
    for (size_t i = 1; i <= code.size(); ++i) {
      bool failed = false;
      std::string instruction = code.substr(0, i);
      for (size_t j = 0; j < code.size(); ++j) {
        size_t loc = j % instruction.size();
        if (code[j] == '?') {
          continue;
        }
        if (instruction[loc] == '?') {
          instruction[loc] = code[j];
          continue;
        }
        if (code[j] != instruction[loc]) {
          failed = true;
          break;
        }
      }
      if (!failed) {
        total += instruction.size();
        break;
      }
    }
  }
  std::cout << "Total instructions: " << total << "\n";
}
