#include <cstddef>
#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>

int main() {
  // std::ifstream file("mini_test.txt");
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
      // std::cout << i_string << std::endl;
      for (int divisor = 1; divisor < i_string.length(); divisor++) {
        if (i_string.length() % divisor == 0) { // find divisors
          // std::cout << "divisor " << divisor << " found for " << i <<
          // std::endl;
          bool all_parts_match = true;
          size_t chunk_size = i_string.size() / divisor;
          // std::cout << chunk_size << std::endl;

          // divisor 1 special case
          if (divisor == 1) {
            for (int index = 1; index < i_string.length(); index += 1) {
              std::string first_chunk = i_string.substr(0, 1);
              std::string current_chunk = i_string.substr(index, 1);

              // std::cout << "First chunk: " << first_chunk
              //           << "current chunk: " << current_chunk << std::endl;
              if (first_chunk != current_chunk) {
                all_parts_match = false;
                break;
              }
            }
            if (all_parts_match == true) {
              std::cout << "Invalid ID found: " << i << std::endl;
              invalid_id_sum += i;
              break;
            }
          } else {
            for (int index = chunk_size;
                 index < i_string.length(); // issue chunk_size = 6 for length 6
                                            // -> needs to be 1 somehow
                 index += chunk_size) {
              std::string first_chunk = i_string.substr(0, chunk_size);
              std::string current_chunk = i_string.substr(index, chunk_size);

              // std::cout << "First chunk: " << first_chunk
              // << "current chunk: " << current_chunk << std::endl;

              if (first_chunk != current_chunk) {
                all_parts_match = false;
                break;
              }
            }
            if (all_parts_match == true) {
              std::cout << "Invalid ID found: " << i << std::endl;
              invalid_id_sum += i;
              break;
            }
          }
        }
      }
    }
  }

  std::cout << "\n" << "Sum of invalid IDs: " << invalid_id_sum << std::endl;

  return 0;
}
