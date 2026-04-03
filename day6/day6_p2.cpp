#include <cstddef>
#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

std::vector<std::string> read_input() {
  // std::ifstream file("test.txt");
  std::ifstream file("input.txt");
  std::vector<std::string> lines;
  std::string line;

  while (std::getline(file, line))
    lines.push_back(line);

  size_t rows = lines.size();
  size_t cols = 0;
  for (auto &l : lines)
    cols = std::max(cols, l.size());

  std::vector<std::string> result;

  for (int c = cols - 1; c >= 0; --c) {
    std::string slice;
    for (size_t r = 0; r < rows; ++r) {
      slice += (c < lines[r].size()) ? lines[r][c] : ' ';
    }
    result.push_back(slice);
  }
  return result;
}

int main(int argc, char *argv[]) {
  auto sliced_input = read_input();
  long running_sum = 0;

  std::vector<long> current;

  for (const auto &s : sliced_input) {
    if (s.empty())
      continue;

    char last = s.back();
    bool has_op = (last == '+' || last == '*');

    std::string num_str = has_op ? s.substr(0, s.size() - 1) : s;

    // Trim whitespace
    size_t first = num_str.find_first_not_of(" \t\n\r");
    size_t last_pos = num_str.find_last_not_of(" \t\n\r");

    if (first == std::string::npos) {
      continue;
    }

    num_str = num_str.substr(first, last_pos - first + 1);

    long value = std::stol(num_str);
    current.push_back(value);

    if (has_op) {
      long result = (last == '*') ? 1 : 0;

      for (long v : current) {
        result = (last == '*') ? result * v : result + v;
      }

      running_sum += result;
      current.clear();
    }
  }

  std::cout << "Running sum: " << running_sum << std::endl;

  return 0;
}
