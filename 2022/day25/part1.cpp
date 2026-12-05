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
  std::string line;
  ssize_t sum = 0;
  while (input >> line) {
    ssize_t num = 0;
    for (char c : line) {
      num *= 5;
      if (c == '-') {
        num -= 1;
      } else if (c == '=') {
        num -= 2;
      } else {
        num += c - '0';
      }
    }
    sum += num;
  }
  std::cout << "Raw sum: " << sum << "\n";
  std::string snafu;
  while (sum != 0) {
    int rem = sum % 5;
    sum /= 5;
    if (rem >= 3) {
      rem -= 5;
      sum += 1;
    }
    if (rem == -2) {
      snafu = '=' + snafu;
    } else if (rem == -1) {
      snafu = '-' + snafu;
    } else {
      snafu = char('0' + rem) + snafu;
    }
  }
  std::cout << "SNAFU sum: " << snafu << "\n";
}
