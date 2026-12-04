#include <fstream>
#include <iostream>
#include <unordered_map>

struct Monkey {
  bool is_value;
  ssize_t value;
  char operation;
  std::string left;
  std::string right;
};

ssize_t evaluate(const std::string& name,
                 std::unordered_map<std::string, Monkey>& monkeys) {
  Monkey& m = monkeys.at(name);
  if (m.is_value) {
    return m.value;
  }
  ssize_t left = evaluate(m.left, monkeys);
  ssize_t right = evaluate(m.right, monkeys);
  ssize_t result;
  switch (m.operation) {
    case '+':
      result = left + right;
      break;
    case '-':
      result = left - right;
      break;
    case '*':
      result = left * right;
      break;
    case '/':
      result = left / right;
      break;
  }
  m.is_value = true;
  m.value = result;
  return result;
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
    Monkey m;
    if (input >> m.value) {
      m.is_value = true;
    } else {
      input.clear();
      input >> m.left >> m.operation >> m.right;
      m.is_value = false;
    }
    monkeys[name.substr(0, name.size() - 1)] = m;
  }

  std::cout << evaluate("root", monkeys) << "\n";
}