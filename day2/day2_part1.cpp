#include <cstddef>
#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>

int main() {
  // std::ifstream file("test.txt");
  std::ifstream file("input.txt");
  std::string content;
  std::getline(file, content);

  std::stringstream ss(content);
  std::string pair;

  long long invalid_id_sum = 0;

  while (std::getline(ss, pair, ',')) {
    std::stringstream pair_ss(pair);
    long lower, upper; // range
    char hyphen;

    pair_ss >> lower >> hyphen >> upper;

    std::cout << "Pair: " << lower << " - " << upper << std::endl;

    for (long i = lower; i <= upper; i++) {
      std::string i_string = std::to_string(i);
      if (i_string.length() % 2 == 0) {
        size_t half = i_string.length() / 2;
        long first_half = std::stoi(i_string.substr(0, half));
        long second_half = std::stoi(i_string.substr(half));

        if (first_half == second_half) {
          std::cout << "Invalid ID found: " << i << std::endl;
          invalid_id_sum += i;
        }
      }
    }
  }

  std::cout << "Sum of invalid IDs: " << invalid_id_sum << std::endl;

  return 0;
}
