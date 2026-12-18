#include <fstream>
#include <iostream>
#include <vector>

size_t read_bits(const std::vector<bool>& trans, size_t& loc, size_t count) {
  size_t value = 0;
  for (size_t i = 0; i < count; ++i) {
    value = (value << 1) | trans[loc++];
  }
  return value;
}

size_t read_literal_value(const std::vector<bool>& trans, size_t& loc) {
  size_t value = 0;
  while (true) {
    bool prefix = trans[loc++];
    for (size_t i = 0; i < 4; ++i) {
      value = (value << 1) | trans[loc++];
    }
    if (!prefix) break;
  }
  return value;
}

size_t read_packet(const std::vector<bool>& trans, size_t& loc) {
  size_t version = read_bits(trans, loc, 3);
  size_t type_id = read_bits(trans, loc, 3);
  if (type_id == 4) {
    while (true) {
      bool prefix = trans[loc++];
      loc += 4;
      if (!prefix) break;
    }
    return version;
  } else {
    bool length_type_id = trans[loc++];
    if (length_type_id == 0) {
      size_t total_length = read_bits(trans, loc, 15);
      size_t start = loc;
      while (loc < start + total_length) {
        version += read_packet(trans, loc);
      }
    } else {
      size_t num_sub_packets = read_bits(trans, loc, 11);
      for (size_t i = 0; i < num_sub_packets; ++i) {
        version += read_packet(trans, loc);
      }
    }
  }
  return version;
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
  std::vector<bool> trans;
  std::string line;
  std::getline(input, line);
  for (char c : line) {
    int val = c - '0';
    if (c >= 'A' && c <= 'F') {
      val = c - 'A' + 10;
    }
    trans.push_back(val / 8 & 1);
    trans.push_back(val / 4 & 1);
    trans.push_back(val / 2 & 1);
    trans.push_back(val / 1 & 1);
  }
  size_t loc = 0;
  size_t version_sum = read_packet(trans, loc);
  std::cout << "Version sum: " << version_sum << "\n";
}
