#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

struct Instruction {
  char code;
  ssize_t arg;
  bool run = false;
};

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
  std::vector<Instruction> instructions;
  while (std::getline(input, line)) {
    std::string temp;
    std::istringstream iss(line);
    iss >> temp;
    Instruction instr;
    instr.run = false;
    instr.code = temp[0];
    iss >> instr.arg;
    instructions.push_back(instr);
  }
  for (auto& instr : instructions) {
    if (instr.code == 'j') {
      instr.code = 'n';
    } else if (instr.code == 'n') {
      instr.code = 'j';
    } else {
      continue;
    }
    ssize_t acc = 0;
    size_t i = 0;
    for (; i < instructions.size();) {
      Instruction& instr = instructions[i];
      if (instr.run) {
        break;
      }
      instr.run = true;
      switch (instr.code) {
        case 'a':
          acc += instr.arg;
          i++;
          break;
        case 'j':
          i += instr.arg;
          break;
        case 'n':
          i++;
          break;
      }
    }
    if (i == instructions.size()) {
      std::cout << "Accumulator: " << acc << "\n";
      return 0;
    }
    for (auto& instr : instructions) {
      instr.run = false;
    }
    if (instr.code == 'j') {
      instr.code = 'n';
    } else if (instr.code == 'n') {
      instr.code = 'j';
    }
  }
  std::cout << "No solution found\n";
  return 1;
}
