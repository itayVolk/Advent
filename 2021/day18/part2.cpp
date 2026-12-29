#include <fstream>
#include <iostream>
#include <memory>
#include <optional>
#include <vector>

struct Num {
  Num(Num const& other) {
    value = other.value;
    parent = nullptr;
    if (other.left) {
      left = std::make_unique<Num>(*other.left);
      left->parent = this;
    }
    if (other.right) {
      right = std::make_unique<Num>(*other.right);
      right->parent = this;
    }
  }
  Num() : parent(nullptr) {}

  std::optional<size_t> value;
  std::unique_ptr<Num> left, right;
  Num* parent;
};

bool explode(Num* num, size_t depth = 1) {
  if (num->value.has_value()) {
    return false;
  }
  Num* l = num->left.get();
  Num* r = num->right.get();
  bool exploded = explode(l, depth + 1);
  exploded = explode(r, depth + 1) || exploded;
  if (depth > 4 && l->value.has_value() && r->value.has_value()) {
    num->value = 0;
    size_t left_val = l->value.value();
    Num* p = num;
    while (p->parent && p->parent->left.get() == p) {
      p = p->parent;
    }
    if (p->parent) {
      Num* left = p->parent->left.get();
      while (!left->value.has_value()) left = left->right.get();
      left->value = left->value.value() + left_val;
    }
    Num* q = num;
    size_t right_val = r->value.value();
    while (q->parent && q->parent->right.get() == q) q = q->parent;
    if (q->parent) {
      Num* right = q->parent->right.get();
      while (!right->value.has_value()) right = right->left.get();
      right->value = right->value.value() + right_val;
    }
    num->left.reset();
    num->right.reset();
    return true;
  }
  return exploded;
}

bool split(Num* num) {
  if (num->value.has_value()) {
    if (num->value.value() >= 10) {
      size_t val = num->value.value();
      num->value.reset();
      num->left = std::make_unique<Num>();
      num->left->value = val / 2;
      num->left->parent = num;
      num->right = std::make_unique<Num>();
      num->right->value = (val + 1) / 2;
      num->right->parent = num;
      return true;
    }
    return false;
  }
  return split(num->left.get()) || split(num->right.get());
}

void print_num(const Num* num) {
  if (num->value.has_value()) {
    std::cout << num->value.value();
  } else {
    std::cout << "[";
    print_num(num->left.get());
    std::cout << ",";
    print_num(num->right.get());
    std::cout << "]";
  }
}

size_t magnitude(const Num* num) {
  if (num->value.has_value()) {
    return num->value.value();
  } else {
    return 3 * magnitude(num->left.get()) + 2 * magnitude(num->right.get());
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
  std::vector<std::unique_ptr<Num>> numbers;
  size_t max_magnitude = 0;
  while (std::getline(input, line)) {
    Num* cur = new Num();
    for (char c : line) {
      if (c == '[') {
        cur->left = std::make_unique<Num>();
        cur->left->parent = cur;
        cur = cur->left.get();
      } else if (c == ']') {
        if (cur->parent) {
          cur = cur->parent;
        }
      } else if (c == ',') {
        cur = cur->parent;
        cur->right = std::make_unique<Num>();
        cur->right->parent = cur;
        cur = cur->right.get();
      } else if (isdigit(c)) {
        if (cur->value.has_value()) {
          cur->value = cur->value.value() * 10 + (c - '0');
        } else {
          cur->value = c - '0';
        }
      }
    }
    for (auto& num : numbers) {
      Num* a = new Num();
      a->left = std::unique_ptr<Num>(new Num(*num));
      a->left->parent = a;
      a->right = std::unique_ptr<Num>(new Num(*cur));
      a->right->parent = a;
      while (explode(a) || split(a)) {
      }
      max_magnitude = std::max(max_magnitude, magnitude(a));
      delete a;
    }
    numbers.push_back(std::unique_ptr<Num>(cur));
  }

  std::cout << "Max Magnitude: " << max_magnitude << "\n";
}
