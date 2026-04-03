#include <algorithm>
#include <cassert>
#include <climits>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <tuple>
#include <vector>

using Matrix = std::vector<std::vector<int>>;

std::vector<int> parseInts(const std::string &s) {
  std::vector<int> v;
  std::stringstream ss(s);
  for (int x; ss >> x; ss.ignore(1))
    v.push_back(x);
  return v;
}

std::tuple<std::vector<int>, std::vector<std::vector<int>>, std::vector<int>>
readInput(std::string line) {
  auto l = line.find('['), r = line.find(']');
  std::vector<char> target_char(line.begin() + l + 1, line.begin() + r);
  std::vector<int> target;
  for (auto c : target_char) {
    if (c == '#') {
      target.push_back(1);
    } else {
      target.push_back(0);
    }
  }

  // ()
  std::vector<std::vector<int>> buttons;
  for (size_t pos = 0; (pos = line.find('(', pos)) != std::string::npos;) {
    size_t end = line.find(')', pos);
    buttons.push_back(parseInts(line.substr(pos + 1, end - pos - 1)));
    pos = end + 1;
  }

  // {}
  l = line.find('{');
  r = line.find('}');
  std::vector<int> joltage = parseInts(line.substr(l + 1, r - l - 1));

  return {target, buttons, joltage};
}

int gaussEliminate(std::vector<std::vector<int>> &aug) {
  int n_rows = aug.size();
  int n_cols = aug[0].size() - 1; // exclude the last column (b)

  int pivot_row = 0;

  for (int col = 0; col < n_cols; col++) {
    int found_row = -1;
    for (int row = pivot_row; row < n_rows; row++) {
      if (aug[row][col] == 1) {
        found_row = row;
        break;
      }
    }

    if (found_row == -1) {
      continue;
    }

    if (found_row != pivot_row) {
      swap(aug[pivot_row], aug[found_row]);
    }

    for (int row = 0; row < n_rows; row++) {
      if (row != pivot_row && aug[row][col] == 1) {
        for (int j = 0; j < aug[row].size(); j++) {
          aug[row][j] ^= aug[pivot_row][j];
        }
      }
    }

    pivot_row++;
  }

  return pivot_row;
}

int main(int argc, char *argv[]) {

  int sum = 0;

  // std::ifstream file("test.txt");
  std::ifstream file("input.txt");
  std::string line;

  while (std::getline(file, line)) {
    auto [target, buttons, joltage] = readInput(line);
    size_t n_lights = target.size();
    size_t n_buttons = buttons.size();

    // matrix A for A x = target
    Matrix A(n_lights, std::vector<int>(n_buttons));
    for (size_t i = 0; i < n_lights; i++) {
      for (size_t j = 0; j < n_buttons; j++) {
        std::vector<int> v = buttons[j];
        if (std::find(v.begin(), v.end(), i) != v.end()) {
          A[i][j] = 1;
        } else {
          A[i][j] = 0;
        }
      }
    }

    // make augmented A|b
    assert(A.size() == target.size());
    Matrix aug = A;
    for (size_t i = 0; i < A.size(); i++) {
      aug[i].resize(A[i].size() + 1);
      aug[i][A[i].size()] = target[i]; // basically append target as a column
    }

    // for (auto row : aug) {
    //   for (auto column : row) {
    //     std::cout << column;
    //   }
    //   std::cout << "\n";
    // }

    // Gaussian elimination
    int rank = gaussEliminate(aug);

    // for (auto row : aug) {
    //   for (auto column : row) {
    //     std::cout << column;
    //   }
    //   std::cout << "\n";
    // }

    // Find pivot cols and free variables
    std::vector<int> pivot_cols;
    std::vector<int> free_variables;

    for (int row = 0; row < rank; row++) {
      for (int col = 0; col < aug[0].size(); col++) {
        if (aug[row][col] == 1) {
          pivot_cols.push_back(col);
          break;
        }
      }
    }
    // Find free columns (columns not in pivot_cols)
    std::vector<bool> is_pivot(n_buttons, false);
    for (int col : pivot_cols) {
      is_pivot[col] = true;
    }

    for (int col = 0; col < n_buttons; col++) {
      if (!is_pivot[col]) {
        free_variables.push_back(col);
      }
    }

    int num_free = free_variables.size();
    int min_presses = INT_MAX;
    for (int mask = 0; mask < (1 << num_free); mask++) {
      std::vector<int> x(n_buttons, 0);

      for (int i = 0; i < num_free; i++) {
        x[free_variables[i]] = (mask >> i) & 1;
      }

      for (int row = rank - 1; row >= 0; row--) {
        int pivot_col = -1;
        for (int col = 0; col < n_buttons; col++) {
          if (aug[row][col] == 1) {
            pivot_col = col;
            break;
          }
        }

        if (pivot_col == -1)
          continue;

        int val = aug[row][n_buttons];
        for (int col = pivot_col + 1; col < n_buttons; col++) {
          if (aug[row][col] == 1) {
            val ^= x[col];
          }
        }
        x[pivot_col] = val;
      }

      int presses = 0;
      for (int i = 0; i < n_buttons; i++) {
        presses += x[i];
      }

      min_presses = std::min(min_presses, presses);
    }

    // std::cout << "Min presses " << min_presses << std::endl;
    sum += min_presses;

    // break;
  }
  std::cout << "Part 1: " << sum << std::endl;

  return 0;
}
