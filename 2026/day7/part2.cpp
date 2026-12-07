#include <array>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct Equation {
  std::vector<std::pair<size_t, double>> terms;
  std::array<double, 2> rhs{};
};

constexpr double eps = 1e-12L;

size_t get_add(std::unordered_map<std::string, size_t>& ids,
               const std::string& id) {
  if (ids.find(id) == ids.end()) {
    size_t loc = ids.size();
    ids[id] = loc;
    return loc;
  } else {
    return ids[id];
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
  std::vector<Equation> equations;
  std::unordered_map<std::string, size_t> ids;
  std::string line;
  while (std::getline(input, line)) {
    std::istringstream iss(line);
    std::string id;
    iss >> id;
    iss.ignore();
    size_t loc = get_add(ids, id);
    Equation equation;
    iss >> id >> id;
    if (id == "at") {
      char c;
      iss >> equation.rhs[0] >> c >> equation.rhs[1];
      equation.terms.push_back({loc, 1});
    } else if (id == "between") {
      equation.terms.push_back({loc, 2});
      iss >> id;
      equation.terms.push_back({get_add(ids, id), -1});
      iss >> id >> id;
      equation.terms.push_back({get_add(ids, id), -1});
    } else {
      std::istringstream shift(id);
      char c;
      shift >> equation.rhs[0] >> c >> equation.rhs[1];
      iss >> id >> id;
      equation.terms.push_back({loc, 1});
      equation.terms.push_back({get_add(ids, id), -1});
    }
    equations.push_back(equation);
  }

  // Convert the equations into an augmented matrix
  std::vector<std::vector<double>> matrix(equations.size(),
                                          std::vector<double>(ids.size() + 2));
  for (size_t r = 0; r < equations.size(); ++r) {
    for (const auto& [column, coefficient] : equations[r].terms) {
      matrix[r][column] += coefficient;
    }
    matrix[r][ids.size()] = equations[r].rhs[0];
    matrix[r][ids.size() + 1] = equations[r].rhs[1];
  }

  std::vector<size_t> pivot(ids.size(), equations.size());
  size_t rank = 0;
  for (size_t column = 0; column < ids.size() && rank < matrix.size();
       ++column) {
    // Find row with largest absolute value in current column for pivot
    size_t best = rank;
    double best_val = std::abs(matrix[best][column]);
    for (size_t r = rank + 1; r < matrix.size(); ++r) {
      if (std::abs(matrix[r][column]) > best_val) {
        best = r;
        best_val = std::abs(matrix[best][column]);
      }
    }
    if (best_val <= eps) {
      continue;
    }
    std::swap(matrix[rank], matrix[best]);

    // Normalize the pivot row so that the pivot element becomes 1
    double mult = 1 / matrix[rank][column];
    for (size_t c = column + 1; c < matrix[rank].size(); ++c) {
      matrix[rank][c] *= mult;
    }
    matrix[rank][column] = 1;

    // Eliminate the current column from all other rows
    for (size_t r = 0; r < matrix.size(); ++r) {
      if (r == rank) {
        continue;
      }
      double factor = matrix[r][column];
      for (size_t c = column + 1; c < matrix[rank].size(); ++c) {
        matrix[r][c] -= factor * matrix[rank][c];
      }
      matrix[r][column] = 0;
    }
    pivot[column] = rank++;
  }

  size_t x_index = ids.find("X")->second;
  double x = matrix[pivot[x_index]][ids.size()];
  double y = matrix[pivot[x_index]][ids.size() + 1];
  std::cout << "Location of X: " << static_cast<ssize_t>(x) << ","
            << static_cast<ssize_t>(y) << "\n";
}