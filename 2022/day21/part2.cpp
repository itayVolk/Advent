// > 797441966
#include <fstream>
#include <iostream>
#include <unordered_map>

struct Monkey {
  bool is_value;
  ssize_t value;
  bool left_humn;
  Monkey* humn_monkey;
  char operation;
  std::string left;
  std::string right;
};

std::pair<Monkey*, ssize_t> evaluate(
    const std::string& name, std::unordered_map<std::string, Monkey>& monkeys) {
  Monkey& m = monkeys.at(name);
  if (name == "humn") {
    return {&m, 0};
  }
  if (m.is_value) {
    return {nullptr, m.value};
  }
  auto left = evaluate(m.left, monkeys);
  auto right = evaluate(m.right, monkeys);
  if (left.first) {
    m.value = right.second;
    m.left_humn = true;
    m.humn_monkey = left.first;
    return {&m, m.value};
  } else if (right.first) {
    m.value = left.second;
    m.left_humn = false;
    m.humn_monkey = right.first;
    return {&m, m.value};
  }
  ssize_t result;
  ssize_t left_value = left.second;
  ssize_t right_value = right.second;
  switch (m.operation) {
    case '+':
      result = left_value + right_value;
      break;
    case '-':
      result = left_value - right_value;
      break;
    case '*':
      result = left_value * right_value;
      break;
    case '/':
      result = left_value / right_value;
      break;
  }
  m.is_value = true;
  m.value = result;
  return {nullptr, m.value};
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
  std::unordered_map<std::string, Monkey> monkeys;
  std::string name;
  while (input >> name) {
    Monkey m{};
    if (input >> m.value) {
      m.is_value = true;
    } else {
      input.clear();
      input >> m.left >> m.operation >> m.right;
      if (name == "root:") {
        m.operation = '=';
      }
      m.is_value = false;
    }
    monkeys[name.substr(0, name.size() - 1)] = m;
  }
  auto [node, human_v] = evaluate("root", monkeys);
  ssize_t human_value = human_v;
  node = node->humn_monkey;
  while (node != nullptr && node->humn_monkey != nullptr) {
    switch (node->operation) {
      case '+':
        human_value -= node->value;
        break;
      case '-':
        if (node->left_humn) {
          human_value = node->value + human_value;
        } else {
          human_value = node->value - human_value;
        }
        break;
      case '*':
        human_value /= node->value;
        break;
      case '/':
        if (node->left_humn) {
          human_value = node->value * human_value;
        } else {
          human_value = node->value / human_value;
        }
        break;
    }
    node = node->humn_monkey;
  }
  std::cout << "Final human value: " << human_value << "\n";
}