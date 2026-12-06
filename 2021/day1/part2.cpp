#include <fstream>
#include <iostream>
#include <deque>

int main(int argc, char** argv) {
  std::string file = "input.txt";
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [input file]\n";
    return 1;
  } else if (argc == 2) {
    file = argv[1];
  }
  std::ifstream input(file);
  size_t count = 0;
  std::deque<size_t> window;
  size_t num;
  while (input >> num) {
    window.push_back(num);
    if (window.size() == 4) {
      if (window[3] > window[0]) {
        count++;
      }
      window.pop_front();
    }
  }
  std::cout << "Count: " << count << "\n";
}
