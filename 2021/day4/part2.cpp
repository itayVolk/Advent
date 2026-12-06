#include <fstream>
#include <iostream>
#include <list>
#include <optional>
#include <sstream>
#include <vector>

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
  std::getline(input, line);
  std::istringstream iss(line);

  std::list<std::vector<std::vector<std::optional<size_t>>>> boards;
  while (std::getline(input, line)) {
    if (line.empty()) {
      boards.push_back({});
      continue;
    }
    std::vector<std::optional<size_t>> board_row;
    std::istringstream row_iss(line);
    size_t val;
    while (row_iss >> val) {
      board_row.push_back(val);
    }
    boards.back().push_back(board_row);
  }

  size_t num;
  while (iss >> num) {
    for (auto it = boards.begin(); it != boards.end();) {
      auto& board = *it;
      std::vector<bool> row_empty(board.size(), true);
      std::vector<bool> col_empty(board[0].size(), true);
      for (size_t i = 0; i < board.size(); ++i) {
        auto& row = board[i];
        for (size_t j = 0; j < row.size(); ++j) {
          auto& cell = row[j];
          if (cell) {
            if (*cell == num) {
              cell.reset();
            } else {
              row_empty[&row - &board[0]] = false;
              col_empty[j] = false;
            }
          }
        }
      }
      bool bingo = false;
      for (bool empty : row_empty) {
        if (empty) {
          bingo = true;
          break;
        }
      }
      for (bool empty : col_empty) {
        if (empty) {
          bingo = true;
          break;
        }
      }
      if (bingo) {
        if (boards.size() == 1) {
          size_t sum = 0;
          for (auto& row : board) {
            for (auto& cell : row) {
              if (cell) {
                sum += *cell;
              }
            }
          }
          std::cout << "Last board score: " << sum * num << "\n";
          return 0;
        }
        it = boards.erase(it);
        continue;
      }
      ++it;
    }
    if (iss.peek() == ',') {
      iss.ignore();
    }
  }
}
