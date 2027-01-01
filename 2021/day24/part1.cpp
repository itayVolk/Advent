#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <optional>
#include <ranges>
#include <vector>

struct Instruction {
  char op;  // Second char is unique identifier for the operation
  size_t a;
  bool is_register;
  ssize_t b;
};

struct State {
  std::array<ssize_t, 4> regs;
  size_t digit;

  bool operator==(const State& other) const {
    return regs == other.regs && digit == other.digit;
  }
};

namespace std {
template <>
struct hash<State> {
  size_t operator()(const State& s) const {
    size_t h = hash<ssize_t>()(s.regs[3]);
    for (size_t i = 0; i < 3; ++i) {
      if (s.regs[i] != 0)
        h ^= hash<ssize_t>()(s.regs[i]) + 0x9e3779b9 + (h << 6) + (h >> 2);
    }
    h ^= hash<size_t>()(s.digit) * 0x9e3779b97f4a7c15ULL;
    h ^= h >> 30;
    h *= 0xbf58476d1ce4e5b9ULL;
    h ^= h >> 27;
    h *= 0x94d049bb133111ebULL;
    h ^= h >> 31;
    return h;
  }
};
}  // namespace std

class FailedSet {
  struct Slot {
    State key{};
    bool used = false;
  };

  std::vector<Slot> slots;
  size_t used = 0;

  void grow() {
    std::vector<Slot> old;
    old.swap(slots);
    slots.resize(old.empty() ? 16 : old.size() * 2);
    used = 0;
    for (const auto& slot : old)
      if (slot.used) insert(slot.key);
  }

 public:
  size_t count(const State& key) const {
    if (slots.empty()) return 0;
    size_t i = std::hash<State>{}(key) & (slots.size() - 1);
    while (slots[i].used) {
      if (slots[i].key == key) return 1;
      i = (i + 1) & (slots.size() - 1);
    }
    return 0;
  }

  void insert(const State& key) {
    if (slots.empty() || (used + 1) * 10 > slots.size() * 7) grow();
    size_t i = std::hash<State>{}(key) & (slots.size() - 1);
    while (slots[i].used) {
      if (slots[i].key == key) return;
      i = (i + 1) & (slots.size() - 1);
    }
    slots[i] = {key, true};
    ++used;
  }

  size_t size() const { return used; }

  void clear() {
    std::vector<Slot>().swap(slots);
    used = 0;
  }
};

std::optional<std::string> max_id(
    size_t digit, const std::array<ssize_t, 4>& regs,
    const std::array<std::vector<Instruction>, 14>& instructions,
    const std::array<size_t, 14>& masks, FailedSet& failed) {
  if (digit > 14) {
    return std::nullopt;
  }
  if (digit == 14) {
    if (regs[3] == 0) {
      return "";
    } else {
      return std::nullopt;
    }
  }
  State key{regs, digit};
  for (size_t r = 0; r < 4; ++r)
    if (!(masks[digit] & (1u << r))) key.regs[r] = 0;
  if (failed.count(key)) {
    return std::nullopt;
  }
  std::array<std::array<ssize_t, 2>, 4> ranges;
  for (size_t i = 0; i < regs.size(); ++i) ranges[i] = {regs[i], regs[i]};
  for (size_t block = digit; block < instructions.size(); ++block) {
    for (const auto& inst : instructions[block]) {
      auto& a = ranges[inst.a];
      if (inst.op == 'n') {
        a = {1, 9};
        continue;
      }
      const auto b = inst.is_register ? ranges[inst.b]
                                      : std::array<ssize_t, 2>{inst.b, inst.b};
      switch (inst.op) {
        case 'd':
          for (size_t i = 0; i < 2; ++i) {
            ssize_t result;
            if (__builtin_add_overflow(a[i], b[i], &result)) {
              if (a[i] < 0) {
                result = std::numeric_limits<ssize_t>::min();
              } else {
                result = std::numeric_limits<ssize_t>::max();
              }
            }
            a[i] = result;
          }
          break;
        case 'u': {
          std::array<ssize_t, 4> products;
          for (size_t i = 0; i < 2; ++i) {
            for (size_t j = 0; j < 2; ++j) {
              ssize_t result;
              if (__builtin_mul_overflow(a[i], b[j], &result)) {
                if ((a[i] < 0) != (b[j] < 0)) {
                  result = std::numeric_limits<ssize_t>::min();
                } else {
                  result = std::numeric_limits<ssize_t>::max();
                }
              }
              products[i * 2 + j] = result;
            }
          }
          auto [lo, hi] = std::minmax_element(products.begin(), products.end());
          a = {*lo, *hi};
          break;
        }
        case 'i':
          if (b[0] == 0 && b[1] == 0) {
            failed.insert(key);
            return std::nullopt;
          }
          if (b[0] == b[1]) {
            std::array<ssize_t, 2> tmp = a;
            for (size_t i = 0; i < 2; ++i) {
              if (a[i] == std::numeric_limits<ssize_t>::min() && b[i] == -1) {
                tmp[i] = std::numeric_limits<ssize_t>::max();
              } else {
                tmp[i] = a[i] / b[i];
              }
            }
            a = {std::min(tmp[0], tmp[1]), std::max(tmp[0], tmp[1])};
          } else {
            a = {std::numeric_limits<ssize_t>::min(),
                 std::numeric_limits<ssize_t>::max()};
          }
          break;
        case 'o':
          if (a[1] < 0 || b[1] <= 0) {
            failed.insert(key);
            return std::nullopt;
          }
          if (a[0] >= 0 && b[0] > 0 && a[1] < b[0]) break;
          if (a[0] == a[1] && b[0] == b[1] && a[0] >= 0 && b[0] > 0) {
            ssize_t remainder = a[0] % b[0];
            a = {remainder, remainder};
          } else {
            a = {0, std::min(a[1], b[1] - 1)};
          }
          break;
        case 'q':
          if (a[1] < b[0] || b[1] < a[0]) {
            a = {0, 0};
          } else if ((inst.is_register &&
                      inst.a == static_cast<size_t>(inst.b)) ||
                     (a[0] == a[1] && b[0] == b[1] && a[0] == b[0])) {
            a = {1, 1};
          } else {
            a = {0, 1};
          }
          break;
      }
    }
  }
  if (ranges[3][0] > 0 || ranges[3][1] < 0) {
    failed.insert(key);
    return std::nullopt;
  }
  for (size_t i = 9; i >= 1; --i) {
    auto cur = regs;
    bool valid = true;
    for (auto& inst : instructions[digit]) {
      ssize_t& a = cur[inst.a];
      if (inst.op == 'n') {
        a = i;
        continue;
      }
      ssize_t b;
      if (inst.is_register) {
        b = cur[inst.b];
      } else {
        b = inst.b;
      }
      switch (inst.op) {
        case 'd':  // add
          a += b;
          break;
        case 'u':  // mul
          a *= b;
          break;
        case 'i':  // div
          if (b == 0) {
            valid = false;
            break;
          }
          a /= b;
          break;
        case 'o':  // mod
          if (a < 0 || b <= 0) {
            valid = false;
            break;
          }
          a %= b;
          break;
        case 'q':  // eql
          a = (a == b);
          break;
      }
      if (!valid) {
        break;
      }
    }
    if (valid) {
      auto next_res = max_id(digit + 1, cur, instructions, masks, failed);
      if (next_res) {
        return std::to_string(i) + *next_res;
      }
    }
  }
  failed.insert(key);
  return std::nullopt;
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
  std::array<std::vector<Instruction>, 14> instructions;
  size_t digit = 0;
  while (std::getline(input, line)) {
    ssize_t b;
    bool is_register = false;
    if (line.size() > 6) {
      if (line[6] >= 'w' && line[6] <= 'z') {
        b = line[6] - 'w';
        is_register = true;
      } else {
        b = std::stoll(line.substr(6));
      }
    }
    if (line[1] == 'n' && !instructions[0].empty()) {  // 'inp' instruction
      ++digit;
    }
    instructions[digit].push_back(
        {line[1], static_cast<size_t>(line[4] - 'w'), is_register, b});
  }
  std::array<size_t, 14> masks{};
  size_t live = 1u << 3;  // Final z
  for (size_t block = instructions.size(); block-- > 0;) {
    for (const auto& inst : instructions[block] | std::views::reverse) {
      size_t a = 1u << inst.a;
      size_t b = inst.is_register ? 1u << inst.b : 0;
      if (inst.op == 'n') {
        live &= ~a;
        continue;
      }
      if (live & a) {
        live &= ~a;
        if (!(inst.op == 'u' && !inst.is_register && inst.b == 0)) {
          live |= a | b;
        }
      }
      // Invalid operations must remain distinguishable.
      if (inst.op == 'i') live |= b;
      if (inst.op == 'o') live |= a | b;
    }
    masks[block] = live;
  }
  FailedSet failed;
  auto result = max_id(0, {0, 0, 0, 0}, instructions, masks, failed);
  if (result) {
    std::cout << "Max ID: " << *result << "\n";
  } else {
    std::cout << "No valid ID found\n";
    return 1;
  }
}
