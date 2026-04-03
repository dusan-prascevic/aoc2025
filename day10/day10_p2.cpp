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

#include <z3++.h>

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

  std::vector<std::vector<int>> buttons;
  for (size_t pos = 0; (pos = line.find('(', pos)) != std::string::npos;) {
    size_t end = line.find(')', pos);
    buttons.push_back(parseInts(line.substr(pos + 1, end - pos - 1)));
    pos = end + 1;
  }

  l = line.find('{');
  r = line.find('}');
  std::vector<int> joltage = parseInts(line.substr(l + 1, r - l - 1));

  return {target, buttons, joltage};
}

int solve_with_z3(const Matrix &A, const std::vector<int> &target) {
  z3::context ctx;
  z3::optimize opt(ctx);

  size_t n_counters = A.size();
  size_t n_buttons = A[0].size();

  // Create integer variables x[0], x[1], ..., x[n_buttons-1]
  std::vector<z3::expr> x;
  for (size_t j = 0; j < n_buttons; j++) {
    x.push_back(ctx.int_const(("x" + std::to_string(j)).c_str()));
  }

  // Add constraints: x[i] >= 0
  for (size_t j = 0; j < n_buttons; j++) {
    opt.add(x[j] >= 0);
  }

  // Add constraints: Ax = target
  for (size_t i = 0; i < n_counters; i++) {
    z3::expr sum = ctx.int_val(0);
    for (size_t j = 0; j < n_buttons; j++) {
      if (A[i][j] != 0) {
        sum = sum + A[i][j] * x[j];
      }
    }
    opt.add(sum == target[i]);
  }

  // Minimize: sum of all x[j]
  z3::expr total = ctx.int_val(0);
  for (size_t j = 0; j < n_buttons; j++) {
    total = total + x[j];
  }
  opt.minimize(total);

  // Solve
  z3::check_result result = opt.check();

  if (result == z3::sat) {
    z3::model m = opt.get_model();
    int presses = 0;
    for (size_t j = 0; j < n_buttons; j++) {
      int val = m.eval(x[j]).get_numeral_int();
      presses += val;
    }
    return presses;
  } else {
    std::cerr << "No solution found" << std::endl;
    return -1;
  }
}

int main(int argc, char *argv[]) {

  int sum = 0;

  // std::ifstream file("test.txt");
  std::ifstream file("input.txt");
  std::string line;

  while (std::getline(file, line)) {
    auto [target, buttons, joltage] = readInput(line);
    size_t n_counters = joltage.size();
    size_t n_buttons = buttons.size();

    // matrix A for A x = joltage
    Matrix A(n_counters, std::vector<int>(n_buttons));
    for (size_t i = 0; i < n_counters; i++) {
      for (size_t j = 0; j < n_buttons; j++) {
        std::vector<int> v = buttons[j];
        if (std::find(v.begin(), v.end(), i) != v.end()) {
          A[i][j] = 1;
        } else {
          A[i][j] = 0;
        }
      }
    }

    int result = solve_with_z3(A, joltage);
    sum += result;
  }

  std::cout << "Part 2: " << sum << std::endl;

  return 0;
}
