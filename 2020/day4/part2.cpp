#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>

size_t number(std::string str) {
  try {
    return std::stoul(str);
  } catch (...) {
    return 0;
  }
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
  std::string line;
  size_t valid = 0, fields = 0;
  while (std::getline(input, line)) {
    if (line.empty()) {
      if (fields == 7) {
        ++valid;
      }
      fields = 0;
      continue;
    }
    std::istringstream iss(line);
    std::string kv;
    while (iss >> kv) {
      std::string key = kv.substr(0, 3);
      if (key.empty()) continue;
      if (key.substr(1) == "yr") {
        if (kv.size() != 8) continue;
        try {
          int year = std::stoi(kv.substr(4));
          switch (key[0]) {
            case 'b':
              if (year < 1920 || year > 2002) continue;
              break;
            case 'i':
              if (year < 2010 || year > 2020) continue;
              break;
            case 'e':
              if (year < 2020 || year > 2030) continue;
              break;
          }
        } catch (...) {
          continue;
        }
      } else if (key == "hgt") {
        if (kv.size() < 5) continue;
        std::string unit = kv.substr(kv.size() - 2);
        try {
          int height = std::stoi(kv.substr(4, kv.size() - 6));
          if (unit == "cm") {
            if (height < 150 || height > 193) continue;
          } else if (unit == "in") {
            if (height < 59 || height > 76) continue;
          } else {
            continue;
          }
        } catch (...) {
          continue;
        }
      } else if (key == "hcl") {
        if (kv.size() != 11 || kv[4] != '#') continue;
        bool valid_field = true;
        for (size_t i = 5; i < 11; ++i) {
          char c = kv[i];
          if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) {
            valid_field = false;
            break;
          }
        }
        if (!valid_field) continue;
      } else if (key == "ecl") {
        if (kv.size() != 7) continue;
        std::string val = kv.substr(4);
        if (val != "amb" && val != "blu" && val != "brn" && val != "gry" &&
            val != "grn" && val != "hzl" && val != "oth")
          continue;
      } else if (key == "pid") {
        if (kv.size() != 13) continue;
        bool valid_field = true;
        for (size_t i = 4; i < 13; ++i) {
          if (kv[i] < '0' || kv[i] > '9') {
            valid_field = false;
            break;
          }
        }
        if (!valid_field) continue;
      }
      if (key == "cid") continue;
      ++fields;
    }
  }
  if (fields == 7) {
    ++valid;
  }
  std::cout << "Valid passports: " << valid << "\n";
  return 0;
}
