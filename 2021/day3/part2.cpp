#include <algorithm>
#include <fstream>
#include <iostream>
#include <list>
#include <optional>

int main(int argc, char** argv) {
  std::string file = "input.txt";
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [input file]\n";
    return 1;
  } else if (argc == 2) {
    file = argv[1];
  }
  std::ifstream input(file);
  std::list<std::string> co2_list, oxy_list;
  size_t total = 0;
  std::string cur;
  while (input >> cur) {
    co2_list.push_back(cur);
    oxy_list.push_back(cur);
    ++total;
  }
  std::optional<size_t> co2, oxy;
  for (size_t i = 0; i < cur.size(); i++) {
    if (!co2) {
      size_t count =
          std::count_if(co2_list.begin(), co2_list.end(),
                        [i](const std::string& s) { return s[i] == '1'; });
      char co2_char = (count < (co2_list.size() + 1) / 2) + '0';
      for (auto it = co2_list.begin(); it != co2_list.end();) {
        if ((*it)[i] != co2_char) {
          it = co2_list.erase(it);
          continue;
        } else {
          ++it;
        }
      }
      if (co2_list.size() == 1) {
        std::cout << "CO2 determined: " << co2_list.front() << "\n";
        co2 = std::stoul(co2_list.front(), nullptr, 2);
      }
    }
    if (!oxy) {
      size_t count =
          std::count_if(oxy_list.begin(), oxy_list.end(),
                        [i](const std::string& s) { return s[i] == '1'; });
      char oxy_char = (count >= (oxy_list.size() + 1) / 2) + '0';
      for (auto it = oxy_list.begin(); it != oxy_list.end();) {
        if ((*it)[i] != oxy_char) {
          it = oxy_list.erase(it);
          continue;
        } else {
          ++it;
        }
      }
      if (oxy_list.size() == 1) {
        std::cout << "Oxy determined: " << oxy_list.front() << "\n";
        oxy = std::stoul(oxy_list.front(), nullptr, 2);
      }
    }
    if (co2 && oxy) {
      break;
    }
  }
  std::cout << "CO2: " << *co2 << ", Oxy: " << *oxy << "\nMult: " << *co2 * *oxy
            << "\n";
}
