#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>
#include <unordered_set>
#include <vector>

struct Instruction {
  bool op = false;
  ssize_t value;
  std::optional<std::pair<bool, ssize_t>> condition;
};

struct Range {
  ssize_t lo;
  ssize_t hi;

  bool operator<(const Range& other) const { return lo < other.lo; }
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
  std::string row;
  std::vector<Instruction> instructions;
  while (std::getline(input, row)) {
    std::istringstream iss(row);
    std::string first, op;
    Instruction instr;
    iss >> first >> first >> first >> op;
    if (op == "+") {
      instr.op = true;
      iss >> instr.value;
    } else {
      instr.value = std::stoll(first);
      iss >> first;
    }
    std::string cond;
    if (iss >> cond) {
      iss >> cond >> cond;
      ssize_t cond_value;
      iss >> cond_value;
      instr.condition = std::make_pair(cond == ">", cond_value);
    }
    instructions.push_back(instr);
  }

  std::vector<Range> ranges{{2026, 2026}};
  for (auto it = instructions.rbegin(); it != instructions.rend(); ++it) {
    const auto& inst = *it;
    std::vector<Range> previous;

    for (auto range : ranges) {
      Range executed;
      if (inst.op) {
        executed = {range.lo - inst.value, range.hi - inst.value};
      } else {
        executed = {inst.value - range.hi, inst.value - range.lo};
      }
      bool execute_valid = true;
      if (inst.condition) {
        const auto& [greater, value] = *inst.condition;
        if (greater) {  // acc <= value
          range.hi = std::min(range.hi, value);
          if (executed.hi > value) {
            executed.lo = std::max(executed.lo, value + 1);
          } else {
            execute_valid = false;
          }
        } else {  // acc >= value
          range.lo = std::max(range.lo, value);
          if (executed.lo < value) {
            executed.hi = std::min(executed.hi, value - 1);
          } else {
            execute_valid = false;
          }
        }
        if (range.lo <= range.hi) {
          previous.push_back(range);
        }
      }
      if (execute_valid && executed.lo <= executed.hi) {
        previous.push_back(executed);
      }
    }

    std::sort(previous.begin(), previous.end());
    ranges.resize(0);
    for (const auto& range : previous) {
      if (!ranges.empty()) {
        auto& last = ranges.back();
        bool adjacent = last.hi != std::numeric_limits<ssize_t>::max() &&
                        range.lo == last.hi + 1;

        if (range.lo <= last.hi || adjacent) {
          last.hi = std::max(last.hi, range.hi);
          continue;
        }
      }
      ranges.push_back(range);
    }
    if (ranges.empty()) {
      break;
    }
  }

  size_t count = 0;
  for (const auto& range : ranges) {
    count += range.hi - range.lo + 1;
  }
  std::cout << "\nCount: " << count << "\n";
  return 0;
}
