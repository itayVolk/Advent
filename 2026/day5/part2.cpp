#include <fstream>
#include <iostream>
#include <optional>
#include <unordered_set>
#include <vector>

std::vector<std::pair<size_t, size_t>> maps;
std::vector<size_t> mult, divs, apnd;

std::optional<size_t> apply_op(size_t res, size_t op) {
  if (op-- == 0) {  // Convert to octal representation
    if (res == 0) {
      return std::nullopt;
    }
    size_t out = 0, mult = 1;
    while (res) {
      out = out + res % 8 * mult;
      mult *= 10;
      res /= 8;
    }
    if (out > 9999) {  // Max 4-digit number
      return std::nullopt;
    }
    return out;
  }
  if (op < maps.size()) {  // Replace digits according to the map
    size_t from = maps[op].first, to = maps[op].second;
    if (res == 0 && from == 0) {
      return to;
    }
    if (res > 9999) {  // Max 4-digit number
      return std::nullopt;
    }
    size_t out = 0, mult = 1;
    while (res) {
      if (res % 10 == from) {
        out = out + to * mult;
      } else {
        out = out + res % 10 * mult;
      }
      res /= 10;
      mult *= 10;
    }
    return out;
  }
  op -= maps.size();
  if (op < mult.size()) {         // Multiply by the specified factor
    if (res * mult[op] > 9999) {  // Max 4-digit number
      return std::nullopt;
    }
    return res * mult[op];
  }
  op -= mult.size();
  if (op < divs.size()) {  // Divide by the specified factor
    return res / divs[op];
  }
  op -= divs.size();
  if (op < apnd.size()) {  // Append the specified digit
    if (res > 999) {       // Max out is 4-digit number
      return std::nullopt;
    }
    return res * 10 + apnd[op];
  }
  throw std::runtime_error("Invalid operation");
}

size_t find_results(const size_t count, std::unordered_set<size_t>& results,
                    size_t res = 0) {
  size_t sum = 0;
  for (size_t i = 0; i < count; ++i) {
    auto next_res = apply_op(res, i);
    if (next_res && results.insert(*next_res).second) {
      sum += *next_res + find_results(count, results, *next_res);
    }
  }
  return sum;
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
  bool has_oct = false, has_back = false;
  std::string command;
  while (input >> command) {
    if (command == "[oct]") {
      has_oct = true;
    } else if (command == "[bksp]") {
      divs.push_back(10);  // Backspace operation represented as division by 10
      has_back = true;
    } else if (command[1] == '*') {
      mult.push_back(static_cast<size_t>(command[2] - '0'));
    } else if (command[1] == '/') {
      divs.push_back(static_cast<size_t>(command[2] - '0'));
    } else if (command[2] == '-') {
      maps.push_back({static_cast<size_t>(command[1] - '0'),
                      static_cast<size_t>(command[4] - '0')});
    } else {
      apnd.push_back(static_cast<size_t>(command[1] - '0'));
    }
  }
  if (!has_oct || !has_back) {
    std::cerr << "Missing required commands\n";
    return 1;
  }

  std::unordered_set<size_t> results;
  size_t count = 1 + mult.size() + divs.size() + apnd.size() + maps.size();
  size_t sum = find_results(count, results);
  std::cout << "Sum of unique results: " << sum << "\n";
}
