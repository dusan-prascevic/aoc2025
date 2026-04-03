#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

std::pair<std::vector<std::vector<int>>, std::vector<char>> read_input() {
  // std::ifstream file("test.txt");
  std::ifstream file("input.txt");
  std::string line;

  std::vector<std::vector<int>> all_ints;
  std::vector<char> all_operations;

  while (std::getline(file, line)) {
    std::istringstream iss(line);
    std::vector<int> ints_per_line;
    int num;
    char operation;

    while (iss >> num) {
      ints_per_line.push_back(num);
    }

    if (!ints_per_line.empty()) {
      all_ints.push_back(ints_per_line);
    } else {
      iss.clear();
      iss.seekg(0);
      while (iss >> operation) {
        all_operations.push_back(operation);
      }
    }
  }
  return {all_ints, all_operations};
}

int main(int argc, char *argv[]) {
  auto [input, operations] = read_input();

  long running_sum = 0;

  for (int i = 0; i < input[1].size(); i++) {
    long interim_result;
    for (int j = 0; j < input.size(); j++) {
      if (j == 0) {
        interim_result = input[j][i];
      } else {
        if (operations[i] == '+') {
          interim_result = interim_result + input[j][i];
        } else if (operations[i] == '*') {
          interim_result = interim_result * input[j][i];
        }
      }
      // std::cout << input[j][i] << std::endl;
    }
    // std::cout << "-----------------------" << std::endl;
    // std::cout << interim_result << std::endl;
    // std::cout << "-----------------------" << std::endl;

    running_sum += interim_result;
    // std::cout << operations[i] << std::endl;
  }
  std::cout << "Final sum: " << running_sum << std::endl;

  return 0;
}
