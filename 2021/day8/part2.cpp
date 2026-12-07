#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

size_t segment(char c) { return c - 'a'; }

int main(int argc, char** argv) {
  std::string file = "input.txt";
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [input file]\n";
    return 1;
  } else if (argc == 2) {
    file = argv[1];
  }
  std::ifstream input(file);
  // Store whether a cable can be connected to a particular segment
  std::array<std::array<bool, 7>, 7> init_options{};
  for (auto& row : init_options) {
    row.fill(true);
  }
  // Expected counts of each segment in the final digit representations
  std::array<size_t, 7> final_counts = {8, 6, 8, 7, 4, 9, 7};
  // Digit representations as bitmasks
  std::array<size_t, 10> digits = {0b1110111, 0b0100100, 0b1011101, 0b1101101,
                                   0b0101110, 0b1101011, 0b1111011, 0b0100101,
                                   0b1111111, 0b1101111};

  std::string line;
  size_t sum = 0;
  while (std::getline(input, line)) {
    std::istringstream iss(line);
    std::array<std::array<bool, 7>, 7> options = init_options;
    std::array<size_t, 7> counts{};
    while (iss >> line && line != "|") {
      // Count the occurrences of each segment in the input pattern
      for (char c : line) {
        ++counts[segment(c)];
      }

      // Update options based on the length of the pattern
      if (line.length() == 2) {
        for (size_t r = 0; r < options.size(); ++r) {
          if (r == segment(line[0]) || r == segment(line[1])) {
            for (size_t c = 0; c < options[r].size(); ++c) {
              // Included in 1, only segments 2 and 5 can be used
              if (c != 2 && c != 5) {
                options[r][c] = false;
              }
            }
          } else {
            // Not included in 1, segments 2 and 5 cannot be used
            options[r][2] = false;
            options[r][5] = false;
          }
        }
      } else if (line.length() == 3) {
        // Handle patterns of length 3 (digit 7)
        for (size_t r = 0; r < options.size(); ++r) {
          if (r == segment(line[0]) || r == segment(line[1]) ||
              r == segment(line[2])) {
            for (size_t c = 0; c < options[r].size(); ++c) {
              // Included in 7, only segments 0, 2, and 5 can be used
              if (c != 0 && c != 2 && c != 5) {
                options[r][c] = false;
              }
            }
          } else {
            // Not included in 7, segments 0, 2, and 5 cannot be used
            options[r][0] = false;
            options[r][2] = false;
            options[r][5] = false;
          }
        }
      } else if (line.length() == 4) {
        // Handle patterns of length 4 (digit 4)
        for (size_t r = 0; r < options.size(); ++r) {
          if (r == segment(line[0]) || r == segment(line[1]) ||
              r == segment(line[2]) || r == segment(line[3])) {
            for (size_t c = 0; c < options[r].size(); ++c) {
              // Included in 4, only segments 1, 2, 3, and 5 can be used
              if (c != 1 && c != 2 && c != 3 && c != 5) {
                options[r][c] = false;
              }
            }
          } else {
            // Not included in 4, segments 1, 2, 3, and 5 cannot be used
            options[r][1] = false;
            options[r][2] = false;
            options[r][3] = false;
            options[r][5] = false;
          }
        }
      }
    }

    std::array<size_t, 7> mapping;
    mapping.fill(7);  // Initialize with an invalid value
    for (size_t r = 0; r < options.size(); ++r) {
      for (size_t c = 0; c < options[r].size(); ++c) {
        if (options[r][c] && counts[r] == final_counts[c]) {
          // Found a valid mapping for this row
          mapping[r] = c;
          break;
        }
      }
    }

    // Decode the output value using the determined mapping
    size_t num = 0;
    while (iss >> line) {
      size_t digit = 0;
      for (char c : line) {
        digit |= 1 << mapping[segment(c)];
      }
      for (size_t d = 0; d < 10; ++d) {
        if (digit == digits[d]) {
          num = num * 10 + d;
          break;
        }
      }
    }
    sum += num;
  }

  std::cout << "Count: " << sum << "\n";
}
