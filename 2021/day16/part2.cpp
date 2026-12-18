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

size_t read_packet(const std::vector<bool>& trans, size_t& loc) {
  loc += 3;
  size_t type_id = read_bits(trans, loc, 3);
  if (type_id == 4) {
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
  bool length_type_id = trans[loc++];
  std::vector<size_t> sub_packet_values;
  if (length_type_id == 0) {
    size_t total_length = read_bits(trans, loc, 15);
    size_t start = loc;
    while (loc < start + total_length) {
      sub_packet_values.push_back(read_packet(trans, loc));
    }
  } else {
    size_t num_sub_packets = read_bits(trans, loc, 11);
    for (size_t i = 0; i < num_sub_packets; ++i) {
      sub_packet_values.push_back(read_packet(trans, loc));
    }
  }
  if (type_id == 0) {
    size_t sum = 0;
    for (size_t val : sub_packet_values) {
      sum += val;
    }
    return sum;
  }
  if (type_id == 1) {
    size_t product = 1;
    for (size_t val : sub_packet_values) {
      product *= val;
    }
    return product;
  }
  if (type_id == 2) {
    size_t min_val = sub_packet_values[0];
    for (size_t val : sub_packet_values) {
      if (val < min_val) min_val = val;
    }
    return min_val;
  }
  if (type_id == 3) {
    size_t max_val = sub_packet_values[0];
    for (size_t val : sub_packet_values) {
      if (val > max_val) max_val = val;
    }
    return max_val;
  }
  if (type_id == 5) {
    return sub_packet_values[0] > sub_packet_values[1];
  }
  if (type_id == 6) {
    return sub_packet_values[0] < sub_packet_values[1];
  }
  return sub_packet_values[0] == sub_packet_values[1];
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
  std::cout << "Packet value: " << version_sum << "\n";
}
