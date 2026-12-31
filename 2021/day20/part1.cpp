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
  std::vector<bool> algorithm;
  std::vector<std::vector<bool>> image;
  std::getline(input, line);
  for (char c : line) {
    algorithm.push_back(c == '#');
  }
  std::getline(input, line);  // Skip the empty line after the algorithm
  while (std::getline(input, line)) {
    std::vector<bool> row;
    for (char c : line) {
      row.push_back(c == '#');
    }
    image.push_back(row);
  }
  bool edge = false;
  for (size_t count = 0; count < 2; ++count) {  // Apply the enhancement twice
    std::vector<std::vector<bool>> new_image(
        image.size() + 4, std::vector<bool>(image[0].size() + 4));
    for (size_t i = 0; i < new_image.size(); ++i) {
      for (size_t j = 0; j < new_image[i].size(); ++j) {
        size_t index = 0;
        for (int di = -1; di <= 1; ++di) {
          for (int dj = -1; dj <= 1; ++dj) {
            index <<= 1;
            size_t ni = i + di - 2;
            size_t nj = j + dj - 2;
            if (ni < image.size() && nj < image[ni].size()) {
              index |= image[ni][nj];
            } else if (edge) {
              index |= 1;
            }
          }
        }
        new_image[i][j] = algorithm[index];
      }
    }
    image = new_image;  // Update the image for the next enhancement
    edge = algorithm[edge ? 511 : 0];  // Update the edge
  }
  size_t lit_count = 0;
  for (const auto& row : image) {
    for (bool pixel : row) {
      if (pixel) {
        ++lit_count;
      }
    }
  }
  std::cout << "Lit pixels: " << lit_count << "\n";
}
