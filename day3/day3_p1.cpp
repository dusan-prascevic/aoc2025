#include <fstream>
#include <iostream>
#include <ostream>
#include <string>

int main() {
  // std::ifstream file("test.txt");
  std::ifstream file("input.txt");
  std::string battery_bank_input;

  int joltage_sum = 0;

  while (std::getline(file, battery_bank_input)) {
    // long battery_bank = std::stol(battery_bank_input);
    // std::cout << battery_bank_input << std::endl;
    const int line_length = battery_bank_input.length();

    int max_first_digit = battery_bank_input[0] - '0';
    int first_index = 0;
    for (int i = 0; i < line_length - 1; i++) {
      int current_digit = battery_bank_input[i] - '0';
      if (current_digit > max_first_digit) {
        max_first_digit = current_digit;
        first_index = i;
      }
    }

    int max_second_digit = battery_bank_input[first_index + 1] - '0';
    for (int second_index = first_index + 2; second_index <= line_length - 1;
         second_index++) {
      int current_digit = battery_bank_input[second_index] - '0';
      if (current_digit > max_second_digit) {
        max_second_digit = current_digit;
      }
    }
    int max_joltage = 10 * (max_first_digit) + max_second_digit;
    joltage_sum += max_joltage;

    std::cout << "Max joltage: " << max_joltage << std::endl;
  }
  std::cout << "Joltage sum: " << joltage_sum << std::endl;
  return 0;
}
