#include <array>
#include <iostream>
#include <unordered_map>

int main() {
  std::unordered_map<size_t, size_t> counts;
  size_t id;
  while (std::cin >> id) {
    ++counts[id];
  }

  std::array<std::pair<size_t, size_t>, 3> result;
  for (auto& [id, count] : result) {
    id = 0;
    count = SIZE_MAX;
  }
  for (const auto& [id, count] : counts) {
    for (size_t i = 0; i < result.size(); ++i) {
      if (count < result[i].second) {
        for (size_t j = result.size() - 1; j > i; --j) {
          result[j] = result[j - 1];
        }
        result[i] = {id, count};
        break;
      }
    }
  }

  size_t mult = 1;
  for (const auto& [id, count] : result) {
    std::cout << id << " " << count << "\n";
    mult *= id;
  }
  std::cout << "Product: " << mult << "\n";
}