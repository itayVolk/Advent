#include <fstream>
#include <iostream>
#include <vector>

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
  std::vector<std::vector<size_t>> heights;
  while (input >> line) {
    std::vector<size_t> row;
    for (char c : line) {
      row.push_back(c - '0');
    }
    heights.push_back(row);
  }
  size_t risk = 0;
  for (size_t i = 0; i < heights.size(); ++i) {
    for (size_t j = 0; j < heights[i].size(); ++j) {
      size_t current = heights[i][j];
      bool low_point = true;
      if (i > 0 && heights[i - 1][j] <= current) low_point = false;
      if (i < heights.size() - 1 && heights[i + 1][j] <= current)
        low_point = false;
      if (j > 0 && heights[i][j - 1] <= current) low_point = false;
      if (j < heights[i].size() - 1 && heights[i][j + 1] <= current)
        low_point = false;
      if (low_point) risk += current + 1;
    }
  }
  std::cout << "Risk levels: " << risk << "\n";
}
