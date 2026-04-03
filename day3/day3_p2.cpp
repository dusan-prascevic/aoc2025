#include <fstream>
#include <iostream>
#include <ostream>
#include <string>
#include <tuple>

std::tuple<int, int> find_max_digit_in_range(std::string battery_bank,
                                             int starting_index,
                                             int final_index) {

  int max_digit_at_x = battery_bank[starting_index] - '0';
  int index_of_max_digit = starting_index;

  if (starting_index > final_index) {
    throw std::invalid_argument("starting_index must be less than final_index");
  } else if (starting_index < final_index) {
    for (int i = starting_index + 1; i <= final_index; i++) {

      int current_digit = battery_bank[i] - '0';
      if (current_digit > max_digit_at_x) {
        max_digit_at_x = current_digit;
        index_of_max_digit = i;
      }
    }
  }
  return {max_digit_at_x, index_of_max_digit};
}

int main() {
  // std::ifstream file("test.txt");
  std::ifstream file("input.txt");
  std::string battery_bank_input;

  long long joltage_sum = 0;

  while (std::getline(file, battery_bank_input)) {
    // long battery_bank = std::stol(battery_bank_input);
    std::cout << battery_bank_input << std::endl;
    const int line_length = battery_bank_input.length();

    std::string joltage_sum_string;
    int starting_index = 0;
    for (int x = 1; x <= 12; x++) { // x (how many digits to find)
      int final_index = (line_length - 13) + x;
      auto [max_digit_at_x, index_of_max_digit] = find_max_digit_in_range(
          battery_bank_input, starting_index, final_index);

      // std::cout << "Max digit: " << max_digit_at_x
      // << " - index: " << index_of_max_digit << std::endl;
      starting_index = index_of_max_digit + 1;
      joltage_sum_string.push_back(max_digit_at_x + '0');
    }
    std::cout << "Max joltage: " << joltage_sum_string << std::endl;
    joltage_sum += std::stol(joltage_sum_string);
  }
  std::cout << "Sum joltage: " << joltage_sum << std::endl;
  return 0;
}
